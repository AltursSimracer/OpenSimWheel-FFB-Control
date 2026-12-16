#!/usr/bin/env python3
import os, glob, struct, time

def find_pxn_hidraw2():
    for hidraw in sorted(glob.glob("/dev/hidraw*")):
        name = os.path.basename(hidraw)
        uevent_path = f"/sys/class/hidraw/{name}/device/uevent"
        if not os.path.exists(uevent_path):
            continue
        with open(uevent_path) as f:
            content = f.read().upper()
        # VID 36E6, PID 4003 e descriptor 29 byte (if02 -> hidraw2)
        if "36E6" in content and "4003" in content:
            desc_path = f"/sys/class/hidraw/{name}/device/report_descriptor"
            if os.path.exists(desc_path):
                with open(desc_path, "rb") as df:
                    if len(df.read()) == 29:
                        return hidraw
    return None

def send_pxn_cmd(fd, payload_bytes):
    pkt = bytearray(63)
    pkt[:len(payload_bytes)] = payload_bytes
    os.write(fd, pkt)

def set_hardware_center(fd):
    # Comando 0x23: Set Center Hardware su flash PXN VD10
    send_pxn_cmd(fd, bytes([0x01, 0x23, 0x06, 0x01, 0x02, 0x01]))
    time.sleep(0.05)
    send_pxn_cmd(fd, bytes([0x01, 0xfd, 0x02, 0x00, 0x00]))

def set_hardware_angle(fd, degrees, max_force_pct=100):
    deg_clamped = max(180, min(1440, int(degrees)))
    force_clamped = max(0, min(100, int(max_force_pct)))
    lo = deg_clamped & 0xFF
    hi = (deg_clamped >> 8) & 0xFF
    # Comando 0x41 0xE0 0x09: Gradi (uint16 LE) + Forza & DSP %
    cmd = bytes([
        0x01, 0x41, 0xe0, 0x09,
        lo, hi,
        force_clamped, 0x64, 0x64, 0x64, 0x64, 0x64
    ])
    send_pxn_cmd(fd, cmd)

if __name__ == "__main__":
    dev = find_pxn_hidraw2()
    if not dev:
        print("Errore: canale hidraw2 (29 byte) del PXN VD10 non trovato.")
        exit(1)

    print(f"Connesso a {dev}")
    fd = os.open(dev, os.O_RDWR)
    try:
        scelta = input("Premi [1] per SET CENTRO HARDWARE qui, oppure [2] per testare angolo 540°: ").strip()
        if scelta == "1":
            set_hardware_center(fd)
            print("Comando SET CENTRO HARDWARE inviato! Controlla se l'asse segna 0.0°.")
        elif scelta == "2":
            set_hardware_angle(fd, 540, 100)
            print("Angolo hardware impostato a 540°!")
    finally:
        os.close(fd)
