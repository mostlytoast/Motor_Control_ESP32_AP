
#!/usr/bin/env python3

import csv
import sys

partition_file = sys.argv[1]

with open(partition_file, newline="") as f:
    rows = csv.reader(
        line for line in f
        if line.strip() and not line.lstrip().startswith("#")
    )

    partitions = list(rows)

matches = [
    row for row in partitions
    if len(row) >= 5
    and (
        row[0].strip().lower() in ("littlefs", "spiffs")
        or (
            row[1].strip().lower() == "data"
            and row[2].strip().lower() == "spiffs"
        )
    )
]

if not matches:
    sys.exit("ERROR: No LittleFS/SPIFFS partition found")

offset = matches[0][3].strip()

if not offset:
    sys.exit("ERROR: LittleFS partition has no explicit offset")

try:
    print(hex(int(offset, 0)))
except ValueError:
    sys.exit(f"ERROR: Invalid partition offset: {offset}")

