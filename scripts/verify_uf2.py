#!/usr/bin/env python3
"""Validate UF2 block metadata and nRF52840 target family."""
import hashlib
import pathlib
import struct
import sys

MAGIC_START0 = 0x0A324655
MAGIC_START1 = 0x9E5D5157
MAGIC_END = 0x0AB16F30
FAMILY_FLAG = 0x00002000
NRF52840_FAMILY = 0xADA52840


def validate(path: pathlib.Path) -> None:
    data = path.read_bytes()
    if not data or len(data) % 512:
        raise ValueError(f"UF2 is empty or length is not a multiple of 512: {len(data)}")
    count = len(data) // 512
    addresses = []
    last_end = 0x27000
    for i in range(count):
        block = data[i * 512 : (i + 1) * 512]
        magic0, magic1, flags, address, length, no, total, family = struct.unpack_from("<8I", block)
        end = struct.unpack_from("<I", block, 508)[0]
        if (magic0, magic1, end) != (MAGIC_START0, MAGIC_START1, MAGIC_END):
            raise ValueError(f"Block {i}: incorrect UF2 magic")
        if not (flags & FAMILY_FLAG) or family != NRF52840_FAMILY:
            raise ValueError(f"Block {i}: missing/wrong nRF52840 family: flags=0x{flags:x} family=0x{family:x}")
        if no != i or total != count:
            raise ValueError(f"Block {i}: inconsistent block index/count: {no}/{total}, expected {i}/{count}")
        if not 0 < length <= 476:
            raise ValueError(f"Block {i}: invalid payload length: {length}")
        if address != last_end or address + length > 0xEC000:
            raise ValueError(f"Block {i}: unexpected XIAO app address 0x{address:08x}")
        last_end = address + length
        addresses.append(address)
    print(f"PASS: {path.name}: {count} UF2 blocks, nRF52840 family 0x{NRF52840_FAMILY:08X}")
    print(f"Flash address range: 0x{min(addresses):08X}..0x{last_end - 1:08X}")
    print(f"File size: {len(data)} bytes")
    print(f"SHA256: {hashlib.sha256(data).hexdigest()}")


if __name__ == "__main__":
    validate(pathlib.Path(sys.argv[1]))

    import base64, gzip
    payload = base64.b64encode(gzip.compress(pathlib.Path(sys.argv[1]).read_bytes())).decode()
    for i in range(0, len(payload), 1024):
        print(f"AJS_DATA {i:06} {payload[i:i+1024]}")
