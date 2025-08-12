#!/bin/bash

BUILD_CONFIGS=("esp32dev-com-2404" "esp32dev-com-2308-modified")

if [[ $1 == "--ignore-tag" ]]; then
	echo "Skip tagging... "
else
	is_clean=$(git status | grep "nothing to commit")
	if [[ -z $is_clean ]]; then
		echo "Error: Source tree has uncommited changes or untracked files, add/commit them before package the release... "
		exit 1
	fi
fi

echo "Building..."
for config in "${BUILD_CONFIGS[@]}"; do
	pio run -e $config
	pio run -t buildfs -e $config
done

echo "Creating FERP-CoM Release Package"
FW_VERSION_STRING=$(cat ./src/Application/version.h | grep "#define.*FW_VERSION_COM" | head -1)
#output should like below
#define FW_VERSION "1.0.5"
FW_VERSION_STR2=$(echo $FW_VERSION_STRING | sed -e "s/#define FW_VERSION_COM //g")
FW_VERSION=$(echo $FW_VERSION_STR2 | sed -e 's/"//g')

# CFG_VERSION_STRING=$(cat ./Keypad_12_Btn/Keypad_Src/App/com_handler.c | grep "#define.*CONFIG_VERSION")
# CFG_VERSION_STR2=$(echo $CFG_VERSION_STRING | sed -e "s/#define CONFIG_VERSION //g")
# CFG_VERSION=$(echo $CFG_VERSION_STR2 | sed -e 's/"//g')

# echo $FW_VERSION
# echo $FW_VERSION_STRING
# echo $FW_VERSION_STR2
# echo $CFG_VERSION

FILE_VERSION="FW_"${FW_VERSION}

if [[ $1 == "--ignore-tag" ]]; then
	echo "Skip tagging... "
else
	is_tagged=$(git tag | grep "COM-V$FW_VERSION")
	if [[ ! -z $is_tagged ]]; then
		echo "Version is already Tagged, Update it before proceeding"
		exit 1
	fi

	git tag "COM-V$FW_VERSION"
	git push origin "COM-V$FW_VERSION"	
	CURRENT_BRANCH=$(git branch --show-current)
	git push origin ${CURRENT_BRANCH}
fi

FOLDER_NAME="FERP_IoT_COM_Release_"$FILE_VERSION
echo $FOLDER_NAME

BUILD_FOLDER="./.pio/build/"
BUILD_CONFIGS=("esp32dev-com-2404" "esp32dev-com-2308-modified" )

# Assuming FOLDER_NAME is already set somewhere in your script
# echo $FILE_VERSION

# Iterate over each build configuration
for config in "${BUILD_CONFIGS[@]}"; do
    mkdir -p "$FOLDER_NAME" "$FOLDER_NAME/$config"
    cp "${BUILD_FOLDER}/${config}/"*.bin "$FOLDER_NAME/$config/"
    # cp "${BUILD_FOLDER}/${config}/"*.elf "$FOLDER_NAME/$config/"
    # cp "${BUILD_FOLDER}/${config}/"*.map "$FOLDER_NAME/$config/"
    cp "${BUILD_FOLDER}/../../scripts/flash-esp32-same-dircectory.sh" "$FOLDER_NAME/$config/"
done

tar -czf ./${FOLDER_NAME}.tar.gz ./${FOLDER_NAME}
rm -rf $FOLDER_NAME
TODAY=$(date '+%Y%m%d')
# mkdir -p ../../../../Releases/$TODAY
# cp -r ./$FOLDER_NAME.tar.gz ../../../../Releases/$TODAY
mkdir -p ../../../../Releases/FERP-Com
cp -r ./$FOLDER_NAME.tar.gz ../../../../Releases/FERP-Com
rm ./$FOLDER_NAME.tar.gz
