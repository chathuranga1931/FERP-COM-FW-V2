

# #!/bin/bash



#!/bin/bash


ip_address=$1


URL="http://${ip_address}/updateFirmwareBin"
echo $URL

# curl -F "file=@firmware.bin" http://192.168.1.6/updateFirmwareBin
curl -F "file=@${2}" "$URL"

# # Define key-value pairs in a simple list
# device_list="P02 48:e7:29:33:0f:34
# SP02 48:e7:29:33:0f:34
# SD01 48:e7:29:33:10:e8
# D03 48:e7:29:33:10:e8
# D01 48:e7:29:33:0f:c4
# D02 48:e7:29:33:0f:c4
# SP01 48:e7:29:33:10:28
# P01 48:e7:29:33:10:28
# P02 48:e7:29:33:10:b0
# P03 48:e7:29:33:10:b0"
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

# mac_address_2=$(echo "$mac_address" | sed 's/:/-/g')
# echo ${mac_address_2}
# # ip_address=$(arp -a | grep "$mac_address" | awk '{print $1}')
# #ip_address=$(arp -a | awk '{print $2}' | tr -d '()')
# ip_address=$(arp -a | awk -v mac="$mac_address" '$4 == mac {print $2}' | tr -d '()')

# if [ -n "$ip_address" ]; then
#     echo "MAC: $mac_address - IP: $ip_address"
# else
#     echo "MAC: $mac_address - IP not found"
#     exit 1
# fi

# echo $ip_address


# URL="http://${ip_address}/updateFirmwareBin"
# echo $URL

# # curl -F "file=@firmware.bin" http://192.168.1.6/updateFirmwareBin
# curl -F "file=@${2}" "$URL"
