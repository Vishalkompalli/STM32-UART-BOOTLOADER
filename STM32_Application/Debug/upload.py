import serial
import struct
import time
import zlib
import sys


PORT = "COM9"
BAUDRATE = 9600

CHUNK_SIZE = 128

APP_START = 0x08004000
APP_SIZE = 48 * 1024


def send_command(ser, data):
    ser.write(data)
    ser.flush()


def wait_for_response(ser, expected=None, timeout=3):
    start = time.time()

    while time.time() - start < timeout:

        if ser.in_waiting:

            response = ser.read(1)

            print(
                f"Received: 0x{response[0]:02X} "
                f"({response!r})"
            )

            if expected is not None:
                if response == expected:
                    return True

            else:
                return response

    return False


def main():

    if len(sys.argv) != 2:
        print("Usage:")
        print("  python upload.py firmware.bin")
        return

    filename = sys.argv[1]

    with open(filename, "rb") as f:
        firmware = f.read()

    firmware_size = len(firmware)

    if firmware_size == 0:
        print("Firmware is empty.")
        return

    if firmware_size > APP_SIZE:
        print("Firmware is too large.")
        print(f"Maximum: {APP_SIZE} bytes")
        return

    crc = zlib.crc32(firmware) & 0xFFFFFFFF

    print()
    print("Firmware size :", firmware_size)
    print(f"CRC32         : 0x{crc:08X}")
    print()

    print(f"Opening {PORT}...")

    # ser = serial.Serial(
    #     PORT,
    #     BAUDRATE,
    #     timeout=0.2
    # )

    # time.sleep(0.5)

    # # Clear anything already waiting.
    # ser.reset_input_buffer()
    ser = serial.Serial(
    PORT,
    BAUDRATE,
    timeout=0.2,
    dsrdtr=False,
    rtscts=False)

    ser.dtr = False
    ser.rts = False

    time.sleep(0.5)    

    print("Bootloader should be running.")
    print()

    # --------------------------------------------------
    # START
    # --------------------------------------------------

    packet = (
        b"A" +
        struct.pack("<I", firmware_size) +
        struct.pack("<I", crc)
    )

    print("Sending START...")

    send_command(ser, packet)

    if not wait_for_response(
        ser,
        expected=b"R",
        timeout=3
    ):
        print("ERROR: Bootloader did not respond READY.")
        ser.close()
        return

    print("Bootloader READY.")
    print()

    # --------------------------------------------------
    # DATA
    # --------------------------------------------------

    offset = 0

    while offset < firmware_size:

        chunk = firmware[
            offset:
            offset + CHUNK_SIZE
        ]

        packet = (
            b"D" +
            struct.pack("<H", len(chunk)) +
            chunk
        )

        send_command(ser, packet)

        if not wait_for_response(
            ser,
            expected=b"A",
            timeout=3
        ):
            print(
                f"ERROR: No ACK at offset {offset}"
            )
            ser.close()
            return

        offset += len(chunk)

        percentage = (
            offset * 100
        ) // firmware_size

        print(
            f"\rUploading: {percentage:3d}% "
            f"({offset}/{firmware_size})",
            end=""
        )

    print()
    print()

    # --------------------------------------------------
    # END
    # --------------------------------------------------

    print("Sending END...")

    send_command(ser, b"E")

    response = wait_for_response(
        ser,
        timeout=5
    )

    if response == b"S":

        print()
        print("UPDATE SUCCESSFUL")
        print("Bootloader should jump to application.")

    elif response == b"F":

        print()
        print("UPDATE FAILED")
        print("CRC or application validation failed.")

    else:

        print()
        print("Unexpected response.")

    ser.close()


if __name__ == "__main__":
    main()