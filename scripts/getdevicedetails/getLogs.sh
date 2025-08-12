mac_address="$1"
ip_address=$(arp -a | grep "$mac_address" | awk '{print $1}')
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

# URL="http://${ip_address}/showFileSD?filename=log-${next_logid}.log"
# curl -o tmp "$URL"
# HTTP_STATUS=$?
# if [ $HTTP_STATUS -eq 0 ]; then
#   echo "GET request successful. Log file saved as tmp."
#   is_rotated=1
# else
#   echo "GET request failed with HTTP status code: $HTTP_STATUS"
#   exit 1
# fi

getfile() {
    local loc_logid="$1"

    URL="http://${ip_address}/showFileSD?filename=log-${loc_logid}.log"
    echo $URL
    curl -o "${mac_address}-log-${loc_logid}.log" "$URL"
    HTTP_STATUS=$?
    if [ $HTTP_STATUS -eq 0 ]; then
        echo "GET request successful. Log file saved as log-${loc_logid}.log"
    else
        echo "GET request failed with HTTP status code: $HTTP_STATUS"
        exit 1
    fi
}

echo
is_rotated=0
logid=$(cat logfileindex)
echo "Current Log ID = ${logid}"
echo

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
            break
            ;;
        *)
            echo "Invalid choice. Please press 'y' to continue or 'n' to exit."
            ;;
    esac

    # remove leading zeros
    integer_range=$(echo "$logid" | sed 's/^0*//')

    if [[ ! $integer_range =~ ^[0-9]+$ ]]; then
      integer_range=0
    fi
    
    if [ "$integer_range" -eq 0 ]; then
		integer_range=99
	else
		((integer_range--))
	fi
    next_logid=$(printf "%03d" "$integer_range")
    echo "Next Log Id = ${next_logid}"
    logid=${next_logid}
done

