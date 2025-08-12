curl -F "file=@$PWD/../data/index.html" http://ferp-iot-com34865d39bc80/upload
curl -X POST -F "data=@index.html" http://192.168.1.39/upload
