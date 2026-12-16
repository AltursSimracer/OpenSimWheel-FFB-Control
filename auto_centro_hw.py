#!/usr/bin/env python3
import os, sys, glob, time, struct, fcntl, select, ctypes

EVIOCGNAME   = 0x81004506
EVIOCGABS_X  = 0x80184540
EVIOCSFF     = 0x40304580
EVIOCRMFF    = 0x40044581
EV_ABS       = 0x03
EV_FF        = 0x15
ABS_X        = 0x00
FF_CONSTANT  = 0x50
FF_SPRING    = 0x53
FF_GAIN      = 0x60

class ff_replay(ctypes.Structure):
    _fields_ = [("length", ctypes.c_uint16), ("delay", ctypes.c_uint16)]
class ff_trigger(ctypes.Structure):
    _fields_ = [("button", ctypes.c_uint16), ("interval", ctypes.c_uint16)]
class ff_envelope(ctypes.Structure):
    _fields_ = [("attack_length", ctypes.c_uint16), ("attack_level", ctypes.c_uint16),
                ("fade_length", ctypes.c_uint16), ("fade_level", ctypes.c_uint16)]
class ff_constant_effect(ctypes.Structure):
    _fields_ = [("level", ctypes.c_int16), ("envelope", ff_envelope)]
class ff_condition_effect(ctypes.Structure):
    _fields_ = [("right_saturation", ctypes.c_uint16), ("left_saturation", ctypes.c_uint16),
                ("right_coeff", ctypes.c_int16), ("left_coeff", ctypes.c_int16),
                ("deadband", ctypes.c_uint16), ("center", ctypes.c_int16)]
class ff_union(ctypes.Union):
    _fields_ = [("constant", ff_constant_effect), ("condition", ff_condition_effect * 2)]
class ff_effect(ctypes.Structure):
    _fields_ = [("type", ctypes.c_uint16), ("id", ctypes.c_int16), ("direction", ctypes.c_uint16),
                ("trigger", ff_trigger), ("replay", ff_replay), ("u", ff_union)]

def send_ev(fd, etype, code, val):
    os.write(fd, struct.pack("@llHHi", 0, 0, etype, code, val))

def find_vd10_event():
    for fn in sorted(os.listdir("/dev/input")):
        if not fn.startswith("event"): continue
        path = f"/dev/input/{fn}"
        try:
            fd = os.open(path, os.O_RDWR | os.O_NONBLOCK)
            name = fcntl.ioctl(fd, EVIOCGNAME, b"\x00" * 256).split(b"\x00")[0].decode(errors="ignore")
            if "VD10" in name:
                abs_info = fcntl.ioctl(fd, EVIOCGABS_X, b"\x00" * 24)
                val, vmin, vmax, _, _, _ = struct.unpack("6i", abs_info)
                if (vmax - vmin) > 1000:
                    return fd, path, vmin, vmax, val
            os.close(fd)
        except Exception:
            pass
    return None

def find_pxn_hidraw2():
    for hidraw in sorted(glob.glob("/dev/hidraw*")):
        name = os.path.basename(hidraw)
        uevent_path = f"/sys/class/hidraw/{name}/device/uevent"
        if not os.path.exists(uevent_path):
            continue
        with open(uevent_path) as f:
            content = f.read().upper()
        if "36E6" in content and "4003" in content:
            desc_path = f"/sys/class/hidraw/{name}/device/report_descriptor"
            if os.path.exists(desc_path):
                with open(desc_path, "rb") as df:
                    if len(df.read()) == 29:
                        return hidraw
    return None

def write_hardware_center(hidraw_path):
    fd_hid = os.open(hidraw_path, os.O_RDWR)
    try:
        pkt1 = bytearray(63)
        pkt1[:6] = bytes([0x01, 0x23, 0x06, 0x01, 0x02, 0x01])
        os.write(fd_hid, pkt1)
        time.sleep(0.05)
        pkt2 = bytearray(63)
        pkt2[:5] = bytes([0x01, 0xfd, 0x02, 0x00, 0x00])
        os.write(fd_hid, pkt2)
    finally:
        os.close(fd_hid)

def read_pos(fd, current):
    while True:
        r, _, _ = select.select([fd], [], [], 0)
        if not r: break
        data = os.read(fd, 24)
        if len(data) < 24: break
        _, _, etype, code, val = struct.unpack("@llHHi", data)
        if etype == EV_ABS and code == ABS_X:
            current = val
    return current

def stop_ff(fd, eff_id):
    if eff_id >= 0:
        send_ev(fd, EV_FF, eff_id, 0)
        fcntl.ioctl(fd, EVIOCRMFF, eff_id)

def scan_endstop(fd, sign, pos):
    eff = ff_effect()
    eff.type = FF_CONSTANT
    eff.id = -1
    eff.direction = 0x4000
    eff.replay.length = 6000
    eff.u.constant.level = int(sign * 0.16 * 32767)
    fcntl.ioctl(fd, EVIOCSFF, eff)
    send_ev(fd, EV_FF, eff.id, 1)

    last_pos = pos
    moved = False
    still_count = 0
    for _ in range(110):
        time.sleep(0.05)
        pos = read_pos(fd, pos)
        if abs(pos - last_pos) > 30:
            moved = True
            still_count = 0
        elif moved:
            still_count += 1
            if still_count >= 6:
                break
        last_pos = pos

    stop_ff(fd, eff.id)
    return pos

def move_to_center_spring(fd, center_raw, vmin, vmax):
    mid = (vmin + vmax) / 2.0
    half = (vmax - vmin) / 2.0
    center_s16 = int(max(-32767, min(32767, ((center_raw - mid) / half) * 32767)))

    eff = ff_effect()
    eff.type = FF_SPRING
    eff.id = -1
    eff.direction = 0x4000
    eff.replay.length = 2500
    eff.u.condition[0].right_saturation = 0x4500
    eff.u.condition[0].left_saturation = 0x4500
    eff.u.condition[0].right_coeff = 0x3500
    eff.u.condition[0].left_coeff = 0x3500
    eff.u.condition[0].deadband = 0x0010
    eff.u.condition[0].center = center_s16
    fcntl.ioctl(fd, EVIOCSFF, eff)
    send_ev(fd, EV_FF, eff.id, 1)
    time.sleep(2.5)
    stop_ff(fd, eff.id)

def main():
    ev = find_vd10_event()
    hid_dev = find_pxn_hidraw2()
    if not ev or not hid_dev:
        print(f"Errore rilevamento -> ev={ev}, hid_dev={hid_dev}")
        sys.exit(1)

    fd, path, vmin, vmax, pos = ev
    send_ev(fd, EV_FF, FF_GAIN, 0xFFFF)
    print(f"Trovata VD10 su {path} (range {vmin}..{vmax}) e {hid_dev}")

    if "--manuale" in sys.argv:
        input("1. Ruota tutto a SINISTRA fino al blocco e premi INVIO...")
        lim1 = read_pos(fd, pos)
        input("2. Ruota tutto a DESTRA fino al blocco e premi INVIO...")
        lim2 = read_pos(fd, lim1)
    else:
        print("Ricerca dolce fine-corsa 1 (lascia libero il volante)...")
        lim1 = scan_endstop(fd, -1, pos)
        print(f" -> Blocco 1: {lim1}")
        time.sleep(0.3)
        print("Ricerca dolce fine-corsa 2...")
        lim2 = scan_endstop(fd, 1, lim1)
        print(f" -> Blocco 2: {lim2}")

    center_raw = int((lim1 + lim2) / 2)
    print(f"Centro matematico calcolato: raw={center_raw}")
    print("Riporto il volante al centro reale...")
    move_to_center_spring(fd, center_raw, vmin, vmax)
    time.sleep(0.2)

    print("Scrittura punto zero (0.0°) nella flash firmware PXN VD10...")
    write_hardware_center(hid_dev)
    time.sleep(0.2)
    final_pos = read_pos(fd, center_raw)
    print(f"Completato! Nuovo valore asse hardware: {final_pos}")
    os.close(fd)

if __name__ == "__main__":
    main()
