


#!/bin/bash

# # Define key-value pairs in a simple list
# Define key-value pairs in a simple list

# Define key-value pairs in a simple list
device_list="P02 48:e7:29:33:0f:34
SP02 48:e7:29:33:0f:34
SD01 48:e7:29:33:10:e8
D03 48:e7:29:33:10:e8
D01 48:e7:29:33:0f:c4
D02 48:e7:29:33:0f:c4
SP01 48:e7:29:33:10:28
P01 48:e7:29:33:10:28
P02 48:e7:29:33:10:b0
P03 48:e7:29:33:10:b0"
# # Function to get the value based on the key
# get_value_by_key() {
#     local key=$1
#     local found_value=""
    
#     echo "$device_list" | while read -r k v; do
#         if [ "$k" = "$key" ]; then
#             found_value=$v
#             echo "$found_value"
#             return
#         fi
#     done
# }

# # Example usage
# if [ $# -eq 0 ]; then
#     echo "Usage: $0 <key>"
#     exit 1
# fi

# result=$(get_value_by_key "$1")
# mac_address=$result
# echo "Key: $1, MAC Address: $mac_address"


mac_address="$1"
mac_address_2=$(echo "$mac_address" | sed 's/:/-/g')
echo ${mac_address_2}
# ip_address=$(arp -a | grep "$mac_address" | awk '{print $1}')
#ip_address=$(arp -a | awk '{print $2}' | tr -d '()')
ip_address=$(arp -a | awk -v mac="$mac_address" '$4 == mac {print $2}' | tr -d '()')

if [ -n "$ip_address" ]; then
    echo "MAC: $mac_address - IP: $ip_address"
else
    echo "MAC: $mac_address - IP not found"
    exit 1
fi

# Define the URL
URL="http://${ip_address}/showLogFileSPIFFs?filename=startup.log"
echo $URL
curl -s  -o startup.log "$URL"
HTTP_STATUS=$?

if [ $HTTP_STATUS -eq 0 ]; then
  echo "GET request successful. Log file saved as startup.log."
  cat startup.log
else
  echo "GET request failed with HTTP status code: $HTTP_STATUS"
  exit 1
fi

#URL="http://${ip_address}/getDeviceInformation"
#echo $URL
#device_info=$(curl -s  "$URL")
#echo $device_info

echo
URL="http://${ip_address}/getMainThreadCounter"
echo $URL
output=$(curl -s  "$URL")
echo $output

echo
URL="http://${ip_address}/getDisplayReading"
echo $URL
output=$(curl -s  "$URL")
echo $output

echo
URL="http://${ip_address}/getDeviceInformation"
echo $URL
device_info=$(curl -s  "$URL")
# echo $device_info
# echo 
keys_and_values=$(echo "$device_info" | grep -o '"[^"]\+":\s*"[^"]*"' | sed 's/"//g')
aligned_keys_and_values=$(echo "$keys_and_values" | awk -F':' -v OFS=':' '{ $1=sprintf("%-30s", $1); print }')

# Print the extracted keys and values
echo "Keys and Values:"
echo "$aligned_keys_and_values"
echo

echo
URL="http://${ip_address}/showFileSD?filename=restransmitStatus.json" 
echo $URL
curl -s  -o restransmitStatus.json "$URL"
HTTP_STATUS=$?
if [ $HTTP_STATUS -eq 0 ]; then
  echo "GET request successful. Log file saved as restransmitStatus.json."
  cat restransmitStatus.json
else
  echo "GET request failed with HTTP status code: $HTTP_STATUS"
  exit 1
fi

URL="http://${ip_address}/showFileSD?filename=logfileindex"
echo $URL
curl -s  -o logfileindex "$URL"
HTTP_STATUS=$?
if [ $HTTP_STATUS -eq 0 ]; then
  echo "GET request successful. Log file saved as logfileindex."
#   cat logfileindex
else
  echo "GET request failed with HTTP status code: $HTTP_STATUS"
  exit 1
fi

getfile() {
    local loc_logid="$1"
    echo "IP Address :" ${ip_address}
    echo "Log ID : " ${loc_logid}
    URL1="http://${ip_address}/showFileSD?filename=log-${loc_logid}.log"
    echo "URL: ${URL1}"

    # URL=$("'http://${ip_address}/showFileSD?filename=log-${loc_logid}.log'")
    echo "URL: ${URL1}"
    echo "file name: ${mac_address_2}-${loc_logid}.log"
    curl -o "${mac_address_2}-log-${loc_logid}.log" "$URL1"
    HTTP_STATUS=$?
    if [ $HTTP_STATUS -eq 0 ]; then
        echo "GET request successful. Log file saved as log-${loc_logid}.log"
    else
        echo "GET request failed with HTTP status code: $HTTP_STATUS"
        #exit 1
    fi
}

is_rotated=0
logid=$(cat logfileindex)

# remove leading zeros
integer_range=$(echo "$logid" | sed 's/^0*//')

if [ -z "$integer_range" ]; then
  integer_range=0
fi

next_logid=$(printf "%03d" "$integer_range")
echo "Next Log Id = ${next_logid}"
logid=${next_logid}

echo "Current Log ID = ${logid}"
echo

# curl -o "${mac_address_2}-log-${logid}.log" "http://${ip_address}/showFileSD?filename=log-${logid}.log"

while true; do
    echo
    read -p "Press 'y' get log file ${logid} continue or 'n' to exit: " choice

    case "$choice" in
        [Yy]*)
            echo "Continuing..."
            getfile ${logid}
            echo
            echo
            # Add your actions here
            ;;
        [Nn]*)
            echo "Exiting..."
            mkdir -p logs_${mac_address_2}
            mv ${mac_address_2}-*.log logs_${mac_address_2}/
            break
            ;;
        *)
            echo "Invalid choice. Please press 'y' to continue or 'n' to exit."
            ;;
    esac

    # remove leading zeros
    integer_range=$(echo "$logid" | sed 's/^0*//')

    if [ -z "$integer_range" ]; then
      integer_range=0
    fi
    
    if [ "$integer_range" -eq 0 ]; then
        integer_range=99
    else
        integer_range=$((integer_range - 1))
    fi

    next_logid=$(printf "%03d" "$integer_range")
    echo "Next Log Id = ${next_logid}"
    logid=${next_logid}
done
