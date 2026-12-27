#!/usr/bin/env python3
"""Fail when a firmware image leaves too little room in its OTA app slot.

partitions.csv gives each app slot 0x640000 (6,553,600) bytes. Later work on this
fork needs headroom, so the build must keep MIN_FREE_BYTES unused.
"""
import argparse
import sys
from pathlib import Path

SLOT_BYTES = 6_553_600
MIN_FREE_BYTES = 500_000


def free_bytes(image_size, slot_bytes=SLOT_BYTES):
    return slot_bytes - image_size


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="firmware.bin to measure")
    parser.add_argument("--slot-bytes", type=int, default=SLOT_BYTES)
    parser.add_argument("--min-free", type=int, default=MIN_FREE_BYTES)
    args = parser.parse_args(argv)

    size = args.image.stat().st_size
    free = free_bytes(size, args.slot_bytes)
    print(f"{args.image}: {size} bytes, {free} bytes free of {args.slot_bytes}-byte slot "
          f"(minimum {args.min_free})")
    if free < args.min_free:
        print(f"error: only {free} bytes free, need at least {args.min_free}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
