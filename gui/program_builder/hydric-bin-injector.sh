#!/bin/bash
set -e

echo
echo "Create a placeholder file inside HydricOS (with fwrite and inside 'usrbin/' or 'sysbin/')."
echo "Type 'list [DIR]' and note the start sector (replace '[DIR]' with 'usrbin' or 'sysbin')."
echo -e "\033[31;1mIMPORTANT: \033[0mQuit the emulation before continuing."
echo

read -r -p "Enter the binary's filename: " filename

if [ ! -f "$filename" ]; then
	echo "Error: '$filename' does not exist"
	exit 1
fi

read -r -p "Enter HydricOS's filename (OS binary): " hydric_os

if [  ! -f "$hydric_os" ]; then
	echo "Error: '$hydric_os' does not exist"
	exit 1
fi

read -r -p "Enter the start sector for the file: " start_sector

dd if="$filename" of="$hydric_os" bs=512 seek="$start_sector" count=100 conv=notrunc

echo "Done"
echo "You can now type the filename to execute the binary!"
echo "(be careful not to execute a text file or read/write to a binary)"
