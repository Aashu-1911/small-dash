#!/bin/bash

while true
do
    echo "================================"
    echo " FILE AND DIRECTORY OPERATIONS"
    echo "================================"
    echo "1. Display Current Directory"
    echo "2. List Files and Directories"
    echo "3. Create Directory"
    echo "4. Remove Empty Directory"
    echo "5. Create File"
    echo "6. Display File Contents"
    echo "7. Copy File"
    echo "8. Move/Rename File"
    echo "9. Delete File"
    echo "10. Search for File"
    echo "11. Exit"

    echo "================================"
    echo "Enter your choice:"
    read choice

    case $choice in

    1)
        pwd
        ;;

    2)
        ls -l
        ;;

    3)
        echo "Enter directory name:"
        read dirname
        mkdir -p "$dirname"
        echo "Directory created successfully"
        ;;

    4)
        echo "Enter directory name:"
        read dirname
        rmdir "$dirname"
        ;;

    5)
        echo "Enter file name:"
        read filename
        touch "$filename"
        echo "File created successfully"
        ;;

    6)
        echo "Enter file name:"
        read filename

        if [ -f "$filename" ]; then
            cat "$filename"
        else
            echo "File does not exist"
        fi
        ;;

    7)
        echo "Enter source file:"
        read source

        echo "Enter destination:"
        read destination

        cp "$source" "$destination"
        echo "File copied successfully"
        ;;

    8)
        echo "Enter source file:"
        read source

        echo "Enter new name or destination:"
        read destination

        mv "$source" "$destination"
        echo "File moved/renamed successfully"
        ;;

    9)
        echo "Enter file name to delete:"
        read filename

        rm -i "$filename"
        ;;

    10)
        echo "Enter file name to search:"
        read filename

        find . -name "$filename"
        ;;

    11)
        echo "Exiting program..."
        exit 0
        ;;

    *)
        echo "Invalid choice! Please try again."
        ;;

    esac

    echo ""
done
