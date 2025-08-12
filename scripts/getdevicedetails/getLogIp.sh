loc_logid="$1"
ip_address="$2"

URL="http://${ip_address}/showFileSD?filename=log-${loc_logid}.log"
echo $URL
curl -o "${ip_address}-log-${loc_logid}.log" "$URL"
