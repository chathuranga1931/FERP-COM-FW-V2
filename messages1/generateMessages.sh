#!/bin/bash

# === CONFIGURATION ===
PROTO_DIR="./proto"          # Where your .proto files are
OUT_DIR="./src"     # Where you want generated files
PROTOC="../lib/ProtoBuff/nanopb-0.4.9.1-windows-x86/generator-bin/protoc"               # Path to protoc (assumed installed)
PLUGIN_OPTION="--nanopb_out"  # Use nanopb output

# === CREATE OUTPUT DIR IF NOT EXIST ===
mkdir -p "$OUT_DIR"

# === FIND AND COMPILE ALL .proto FILES ===
for protofile in "$PROTO_DIR"/*.proto
do
    echo "Processing $protofile..."
    $PROTOC --proto_path="$PROTO_DIR" "$PLUGIN_OPTION=$OUT_DIR" "$protofile"

    if [ $? -ne 0 ]; then
        echo "Error compiling $protofile"
        exit 1
    fi
done

echo "All .proto files have been compiled successfully!"