
echo "${1}"

# curl -F "file=@bootloader.bin" ${1}/upload_esp07
# curl -F "file=@partitions_table.bin" ${1}/upload_esp07
curl -F "file=@rtos_dis_tap_esp07.bin" ${1}/upload_esp07
