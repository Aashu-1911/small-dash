#!/bin/bash

# Check and Set File Permissions

echo "=================================="
echo "    FILE SYSTEM PERMISSIONS"
echo "=================================="

# Take file or directory path
echo "Enter file or directory name:"
read path

# Check whether path exists
if [ -e "$path" ]; then

    echo ""
    echo "File/Directory exists"

    # Display current permissions
    echo "Current Permissions:"
    ls -ld "$path"

    # Display ownership
    echo ""
    echo "Ownership Information:"
    stat -c "Owner: %U  Group: %G" "$path"

    # Take new permission
    echo ""
    echo "Enter new permission (e.g. 755, 644):"
    read permission

    # Validate permission
    if [[ "$permission" =~ ^[0-7]{3}$ ]]; then

        # Set permission
        chmod "$permission" "$path"

        echo ""
        echo "Permissions updated successfully"

        # Display updated permissions
        echo "Updated Permissions:"
        ls -ld "$path"

    else
        echo "Invalid permission!"
        echo "Enter a 3-digit permission like 755 or 644."
    fi

else

    echo "File or Directory does not exist"

fi

echo ""
echo "=================================="
