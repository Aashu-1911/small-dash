#!/bin/bash

# Display Disk Space Usage

echo "======================================"
echo "       DISK SPACE USAGE REPORT"
echo "======================================"

# Take directory or mount point as input
read -p "Enter directory path (Press Enter for /): " path

# Set default path
if [ -z "$path" ]; then
    path="/"
fi

# Check whether the path exists
if [ ! -e "$path" ]; then
    echo "Error: Invalid directory or path!"
    exit 1
fi

echo ""
echo "Disk Usage for: $path"
echo "--------------------------------------"

# Display disk space information
df -hP "$path" | awk '
NR == 1 {
    print "Filesystem       Total   Used   Available   Usage"
}
NR == 2 {
    printf "%-16s %-7s %-6s %-11s %s\n",
    $1, $2, $3, $4, $5
}
'

echo "======================================"
