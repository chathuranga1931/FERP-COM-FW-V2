
echo "${1}"

curl -F "file=@../data/esp07/bootloader.bin" ${1}/upload_esp07
curl -F "file=@../data/esp07/partitions_table.bin" ${1}/upload_esp07
curl -F "file=@../data/esp07/rtos_dis_tap_esp07.bin" ${1}/upload_esp07
