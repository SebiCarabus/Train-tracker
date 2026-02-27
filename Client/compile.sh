#!/bin/bash

if [ $# -ne 1 ]; then
FOLDER="."
else 
FOLDER="$1"
fi

if [ ! -d "$FOLDER" ]; then
echo "Folder '$FOLDER' does not exist."
exit 1
fi

CPP_FILES=$(find "$FOLDER" -maxdepth 1 -name "*.cpp")

if [ -z "$CPP_FILES" ]; then
echo "No .cpp files found in '$FOLDER'."
exit 1
fi

OUTPUT="client"

g++ $CPP_FILES -o $OUTPUT

if [ $? -eq 0 ]; then
echo "Compilation successful! Executable: $OUTPUT"
else
echo "Compilation failed!"
fi