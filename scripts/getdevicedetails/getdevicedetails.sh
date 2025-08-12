#!/bin/bash

# Check if the input file is provided as an argument
if [ "$#" -ne 1 ]; then
  echo "Usage: $0 input_file"
  exit 1
fi

input_file="$1"

# Check if the input file exists
if [ ! -f "$input_file" ]; then
  echo "Input file not found: $input_file"
  exit 1
fi

# Loop through each MAC address in the input file
while read -r mac_address; do
  # Use `arp -a` to find the IP address for the given MAC
  ip_address=$(arp -a | grep "$mac_address" | awk '{print $1}')

  if [ -n "$ip_address" ]; then
    echo "MAC: $mac_address - IP: $ip_address"
  else
    echo "MAC: $mac_address - IP not found"
  fi
done < "$input_file"
