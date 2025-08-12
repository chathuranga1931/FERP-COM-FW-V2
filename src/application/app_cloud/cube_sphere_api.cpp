
#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "Crypto.h"
#include "SHA256.h"
#include <Base64.h>
#include "NTPClient.h"

#include "app.h"

#include "cube_sphere_api.h"

#include "hsys_logger.h"
#include "user_config.h"

#define __TAG__  "APP_CSP "

static const char key[] = {"y4M5oJVfjAWeN059p\0"};

static network_configs_t _network_config = {0};
static nozzel_config_t _nozzle_config[NO_NOZZELS] = {0};
static const char * _root_ca = nullptr;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP);

int32_t cube_sphere_send_event(String payload)
{
    int32_t ret = ERROR_OK;
    static WiFiClientSecure _secureClient;
    _secureClient.setCACert(_root_ca);
    HTTPClient http;
                        //https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/ingress/core/v1/device/event
    http.begin(_secureClient, String("https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/ingress/core/v1/device/event"));
    String authentication = "Basic " + String(_network_config.basic_authentication_base64);
    http.addHeader("Authorization", authentication);
    http.addHeader("Content-Type", "application/json");
    int httpResponseCode = http.POST(payload);
    if(httpResponseCode == 201 || httpResponseCode == 200){
        JsonDocument root;
        // LOG_MSG_DEBUG(http.getString());
        deserializeJson(root, http.getString(), DeserializationOption::NestingLimit(20));
        if(root.containsKey("data")){
            JsonArray results = root["data"].as<JsonArray>();
            JsonObject results_device = results[0];
            if(results_device.containsKey("status")){
                String status = results_device["status"].as<String>();
                if(status == "OK"){
                    LOG_MSG_DEBUG("FERP-Cloud: Success");
                }
                else{
                    LOG_MSG_DEBUG("FERP-Cloud: Failed");
                    ret = -1;
                }
            }
        }
    }
    else{
        // write_error("FERP-Cloud: HB Failed, HTTP Response code: " + String(httpResponseCode));
        LOG_MSG_DEBUG("FERP-Cloud: Failed, HTTP Response code: %d", httpResponseCode);
    }
    http.end();

    return ret;
}

String _char_array_to_simple_hex_string(uint8_t * data, size_t length);

String _get_sha256_string(uint8_t * data, size_t length){

    uint8_t tmp_hash[32] = {0};
    SHA256 sha256;
    sha256.reset();
    sha256.update(data, length);
    sha256.finalize(tmp_hash, 32);
    return _char_array_to_simple_hex_string(tmp_hash, 32);
}

String _char_array_to_simple_hex_string(uint8_t * data, size_t length) {
  String result = "";

  for (size_t i = 0; i < length; i++) {
    char hexValue[3] = {0}; // Create a buffer for the two hex characters and null terminator

    // Format the current character as a two-character hex value
    sprintf(hexValue, "%02x", data[i]);

    // Append the formatted hex value to the result string
    result += String(hexValue);
  }

  return result;
}

String _calc_sha256(String nonce, char * mac, const char * key){

    String sha256_MAC_str = _get_sha256_string((uint8_t *)(mac), strlen(mac));

    // LOG_MSG_DEBUG("Input : ");
    // LOG_MSG_DEBUG("Input (MAC): " + String(_device_configs->mac_address_str_cloud_id));
    // LOG_MSG_DEBUG(sha256_MAC_str);

    String input = sha256_MAC_str + String(key) + nonce;
    // LOG_MSG_DEBUG(input);
    return _get_sha256_string((uint8_t *)(input.c_str()), input.length());
}

int32_t cube_sphere_get_nozzle_config(nozzel_config_t * nozzle_config){

    for(int i=0; i<NO_NOZZELS; i++){
        memcpy(&nozzle_config[i], &_nozzle_config[i], sizeof(nozzel_config_t));
    }
    return ERROR_OK;
}

int32_t cube_sphere_register(char * mac_address_str_cloud_id, const char* root_ca){
    int32_t ret = ERROR_APP_CLOUD_INVALID_MAC_ADDRESS;

    do{

        if(strlen(mac_address_str_cloud_id)!= 2*6){
            ret = ERROR_APP_CLOUD_INVALID_MAC_ADDRESS;
            LOG_MSG_DEBUG("mac_address_str_cloud_id is invalid");
            break;
        }

        timeClient.begin();
        timeClient.setTimeOffset(5.5 * 3600.0);

        LOG_MSG_DEBUG("mac_address_str_cloud_id is valid");

        LOG_MSG_DEBUG("Heap before HTTPS request : %ld", ESP.getFreeHeap());

        // _secureClient.setDebugLevel(3);
        // Add as class member or global variable
        static WiFiClientSecure _secureClient;
        _secureClient.setCACert(root_ca);

        HTTPClient http;
        http.begin(_secureClient, String("https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/bootstrap/core/v1/device"));
        const char* headerNames[] = { "www-authenticate" };
        http.collectHeaders(headerNames, 1);
        int httpResponseCode = http.GET();
        bool is_nonce_detected = false;        
        String nonce = "";
        if(httpResponseCode == 401){

            // LOG_MSG_DEBUG("Response code = 401");
            // http.getString();
            String header = http.header(0U);
            // LOG_MSG_DEBUG(header);

            int start = header.indexOf("nonce=\"");
            if (start != -1) {
                // Move the starting position just after "nonce=\""
                start += 7; // Length of "nonce=\""

                // Find the position of the closing double quote
                int end = header.indexOf("\"", start);

                if (end != -1) {
                    // Extract the nonce value
                    nonce = header.substring(start, end);
                    is_nonce_detected = true;

                    // Print the nonce value
                    // LOG_MSG_DEBUG("Nonce value: " + nonce);
                }
                else {
                    LOG_MSG_DEBUG("Nonce value not found.");
                }
            }
            else {
                LOG_MSG_DEBUG("Nonce field not found.");
            }
        }

        if(!is_nonce_detected){
            ret = ERROR_APP_CLOUD_NO_NONCE;
            http.end();
            break;
        }
        http.end();

        LOG_MSG_DEBUG("Heap before HTTPS request : %ld", ESP.getFreeHeap());

        // LOG_MSG_DEBUG("Starting sha calculating....");
        String token = _calc_sha256(nonce, mac_address_str_cloud_id, key);

        LOG_MSG_DEBUG("Getting agent information...");
        http.begin(_secureClient, String("https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/bootstrap/core/v1/device"));
        String authentication = "SAS-AC1 nonce=\"" + nonce + "\" id=\"" + String(mac_address_str_cloud_id) + "\" token=\"" + token + "\"";
        // LOG_MSG_DEBUG("Authorization Value = " + authentication);
        http.addHeader("Authorization", authentication);
        httpResponseCode = http.GET();
        String device_id = "";
        String secret = "";
        bool is_authentication_resolved = false;
        if(httpResponseCode == 201 || httpResponseCode == 200){

            LOG_MSG_DEBUG("FERP-Cloud: Response Received");
            JsonDocument root;
		    // JsonObject root = jsonBuffer.parseObject(http.getString());
            deserializeJson(root, http.getString(), DeserializationOption::NestingLimit(20));
            if(root.containsKey("data")){
                JsonObject data = root["data"].as<JsonObject>();
                if(data.containsKey("device_id")){
                    device_id = data["device_id"].as<String>();
                    LOG_MSG_DEBUG("Device ID = %s", device_id.c_str());
                    // //logger.log_str(device_id);
                }
                else{
                    LOG_MSG_DEBUG("No device ID found");
                    http.end();
                    ret = ERROR_APP_CLOUD_GET_AGENT_CONFIG_FAILED;                    
                    break;
                }

                if(data.containsKey("secret")){
                    secret = data["secret"].as<String>();
                    // //logger.log_str(secret);
                }
                else{
                    LOG_MSG_DEBUG("No secret found");
                    http.end();
                    ret = ERROR_APP_CLOUD_GET_AGENT_CONFIG_FAILED;
                    break;
                }

                is_authentication_resolved = true;
            }

            // Combine agent ID and token with a colon in between
            String agent_id_token = device_id + ":" + secret;

            // Convert the combined string to Base64
            String agent_id_token_base64 = base64::encode(agent_id_token);
            memset(_network_config.agent_uuid, 0, SIZE_OF_UUID);
            memcpy(_network_config.agent_uuid, device_id.c_str(), device_id.length());
            memset(_network_config.basic_authentication_base64, 0, SIZE_OF_SECRET);
            memcpy(_network_config.basic_authentication_base64, agent_id_token_base64.c_str(), agent_id_token_base64.length());
        }
        else{
            // write_error("FERP-Cloud: Failed to get configurations: " + String(httpResponseCode));
            ret = ERROR_APP_CLOUD_GET_AGENT_CONFIG_FAILED;
            http.end();
            break;
        }
        http.end();
        
        LOG_MSG_DEBUG("Heap before HTTPS request : %ld", ESP.getFreeHeap());

        LOG_MSG_DEBUG("Getting Nozzel information...");
        http.begin(_secureClient, String("https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/ingress/core/v1/device/config"));
        authentication = "Basic " + String(_network_config.basic_authentication_base64);
        // LOG_MSG_DEBUG("Authorization Value = " + authentication);
        http.addHeader("Authorization", authentication);
        httpResponseCode = http.GET();
        bool is_nozzle_config_received = false;
        if(httpResponseCode == 201 || httpResponseCode == 200){

            // LOG_MSG_DEBUG("FERP-Cloud: Response Received");
            // {
            //     "data": {
            //         "nozzles": [
            //         {
            //             "device_id": "fbaaaaac-5e3c-4e94-ac57-c22ea3468daf",
            //             "fuel_type": "1",
            //             "id": "D01"
            //         },
            //         {
            //             "device_id": "fbaabaac-5e3c-4e94-ac57-c22ea3468daf",
            //             "fuel_type": "1",
            //             "id": "D09"
            //         }
            //         ]
            //     }
            // }

            JsonDocument  root;
		    deserializeJson(root, http.getString(), DeserializationOption::NestingLimit(20));

            LOG_MSG_DEBUG("Response : %s", root.as<String>().c_str());

            if(root.containsKey("data")){

                JsonObject data = root["data"].as<JsonObject>();
                JsonArray nozzles = data["nozzles"].as<JsonArray>();
                int no_nozzles = nozzles.size();

                if(no_nozzles > NO_NOZZELS){
                    no_nozzles = NO_NOZZELS;
                }

                is_nozzle_config_received = true;
                for(int i=0; i<no_nozzles; i++){

                    JsonObject nozzle = nozzles[i].as<JsonObject>();
                    String device_id = "";
                    String fuel_type = "";
                    String fuel_type_str = "";
                    String nozzle_id = "";

                    if(nozzle.containsKey("device_id")){
                        device_id = nozzle["device_id"].as<String>();
                        LOG_MSG_DEBUG("Nozzle %d Device ID = %s", i, device_id.c_str());
                    }
                    else{
                        //logger.log_str(String(__FILE__) + ":" + String(__LINE__));
                        is_nozzle_config_received = false;
                        http.end();
                        break;
                    }

                    if(nozzle.containsKey("fuel_type")){
                        fuel_type = nozzle["fuel_type"].as<String>();
                        LOG_MSG_DEBUG("Nozzle %d Fuel Type = %s", i, fuel_type.c_str());
                    }
                    else{
                        //logger.log_str(String(__FILE__) + ":" + String(__LINE__));
                        is_nozzle_config_received = false;
                        http.end();
                        break;
                    }

                    if(nozzle.containsKey("id")){
                        nozzle_id = nozzle["id"].as<String>();
                        LOG_MSG_DEBUG("Nozzle %d Nozzle ID = %s", i, nozzle_id.c_str());
                    }
                    else{
                        //logger.log_str(String(__FILE__) + ":" + String(__LINE__));
                        is_nozzle_config_received = false;                        
                        http.end();
                        break;
                    }

                    if(nozzle.containsKey("fuel_type_str")){
                        fuel_type_str = nozzle["fuel_type_str"].as<String>();
                        LOG_MSG_DEBUG("Nozzle %d Fuel Type String = %s", i, fuel_type_str.c_str());
                    }
                    else{
                        //logger.log_str(String(__FILE__) + ":" + String(__LINE__));
                        is_nozzle_config_received = false;
                        http.end();
                        break;
                    }

                    strcpy(_nozzle_config[i].uuid, device_id.c_str());
                    strcpy(_nozzle_config[i].fuel_type, fuel_type.c_str());
                    strcpy(_nozzle_config[i].fuel_type_str, fuel_type_str.c_str());
                    strcpy(_nozzle_config[i].nozzle_id, nozzle_id.c_str());
                }
            }
        }
        else{
            // write_error("FERP-Cloud: Failed to get Nozzel configurations: " + String(httpResponseCode));
            //logger.log_str("FERP-Cloud: Failed to get Nozzel configurations: " + String(httpResponseCode));
            http.end();
            ret = ERROR_APP_CLOUD_GET_NOZZLE_CONFIG_FAILED;
            break;
        }
        http.end();
        
        LOG_MSG_DEBUG("Heap before HTTPS request : %ld", ESP.getFreeHeap());
        
        if(is_nozzle_config_received){
            LOG_MSG_DEBUG("Configuration load successfull.... " );
            for(int i=0; i<NO_NOZZELS; i++){
                // add_line_to_startup_config_in_spiffs("NOZ " + String(i) + " : DEV ID : " + String(nozzle_config[i].uuid));
                // add_line_to_startup_config_in_spiffs("NOZ " + String(i) + " : NOZ ID : " + String(nozzle_config[i].nozzle_id));
                // add_line_to_startup_config_in_spiffs("NOZ " + String(i) + " : FUEL T : " + String(nozzle_config[i].fuel_type));
                // add_line_to_startup_config_in_spiffs("NOZ " + String(i) + " : FUEL T (STR): " + String(nozzle_config[i].fuel_type_str));
            }

            _root_ca = root_ca;

            ret = ERROR_OK;
        }
        else{
            LOG_MSG_DEBUG("Configuration load failed, some parameter is missing.... " );
        }

    }while(false);

    return ret;
}

int32_t cube_sphere_send_hb(heart_beat_info_t hb){

    int32_t ret = ERROR_OK;

    String strJson = "";
    static unsigned long ts_last_more_info = 0;

    do{ 
        JsonDocument jsonBufferPoints;
        JsonObject points = jsonBufferPoints.add<JsonObject>();
        JsonArray array = points["events"].to<JsonArray>(); 
        
        JsonObject root1 = array.add<JsonObject>();
        root1["device"] = String(_network_config.agent_uuid);
        struct timeval now;
        gettimeofday(&now, NULL);
        // root1["time"] = get_formatted_time(now.tv_sec);NTPClient::getFormattedDate
        
        root1["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
        JsonObject measurements1 = root1.createNestedObject("body");
            measurements1["rssi"] = hb.rssi;
            measurements1["uptime"] = hb.uptime_sec;
        root1["event"] = "core/heartbeat";

        JsonObject root2 = array.createNestedObject();
        root2["device"] = String(_nozzle_config[0].uuid);
        root2["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
        JsonObject measurements2 = root2.createNestedObject("body");
            measurements2["rssi"] = hb.rssi;
            measurements2["uptime"] = hb.uptime_sec;
        root2["event"] = "core/heartbeat";

        JsonObject root3 = array.createNestedObject();
        root3["device"] = String(_nozzle_config[1].uuid);
        // root3["time"] = get_formatted_time(now.tv_sec);
        root3["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
        JsonObject measurements3 = root3.createNestedObject("body");
            measurements2["rssi"] = hb.rssi;
            measurements2["uptime"] = hb.uptime_sec;
        root3["event"] = "core/heartbeat";

        String httpRequestJson;
        serializeJson(points, httpRequestJson);

        LOG_MSG_DEBUG("Message : %s", httpRequestJson.c_str());
        
        static WiFiClientSecure _secureClient;
        _secureClient.setCACert(_root_ca);
        HTTPClient http;
                         //https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/ingress/core/v1/device/event
        http.begin(_secureClient, String("https://fuel-iot-core-v2-alw5epn3aq-el.a.run.app/api/ingress/core/v1/device/event"));
        String authentication = "Basic " + String(_network_config.basic_authentication_base64);
        http.addHeader("Authorization", authentication);
        http.addHeader("Content-Type", "application/json");
        int httpResponseCode = http.POST(httpRequestJson);
        if(httpResponseCode == 201 || httpResponseCode == 200){
            JsonDocument root;
            // LOG_MSG_DEBUG(http.getString());
		    deserializeJson(root, http.getString(), DeserializationOption::NestingLimit(20));
            if(root.containsKey("data")){
                JsonArray results = root["data"].as<JsonArray>();
                JsonObject results_device = results[0];
                if(results_device.containsKey("status")){
                    String status = results_device["status"].as<String>();
                    if(status == "OK"){
                        LOG_MSG_DEBUG("FERP-Cloud: HB Success");
                    }
                    else{
                        LOG_MSG_DEBUG("FERP-Cloud: HB Failed");
                    }
                }
            }
        }
        else{
            // write_error("FERP-Cloud: HB Failed, HTTP Response code: " + String(httpResponseCode));
            LOG_MSG_DEBUG("FERP-Cloud: HB Failed, HTTP Response code: %d", httpResponseCode);
        }
        http.end();

    }while(false);

    return ret;

}

int32_t cube_sphere_send_reconnect(reconnect_info_t reconnect){

    int32_t ret = ERROR_OK;
    
    LOG_MSG_DEBUG("FERP-Cloud: Reconnect Event");

    String strJson = "";

    JsonDocument jsonBufferPoints;
    JsonObject points = jsonBufferPoints.add<JsonObject>();
    JsonArray array = points["events"].to<JsonArray>();     
    JsonObject root1 = array.add<JsonObject>();    

    root1["device"] = String(_network_config.agent_uuid);
    struct timeval now;
    gettimeofday(&now, NULL);
    root1["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
    JsonObject measurements1 = root1.createNestedObject("body");
        measurements1["rssi"] = reconnect.rssi;
        measurements1["uptime"] = reconnect.uptime_sec;
        measurements1["local_ip"] = reconnect.ip_address;
        measurements1["wifi_ssid"] = reconnect.ssid;
        measurements1["wifi_password"] = reconnect.password;
    root1["event"] = "core/reconnect";

    serializeJson(points, strJson);
    
    LOG_MSG_DEBUG("Message : %s", strJson.c_str());

    ret = cube_sphere_send_event(strJson);
    if(ret != ERROR_OK)
    {
        LOG_MSG_ERROR("FERP-Cloud: HB Failed, HTTP Response code:");
    }

    return ERROR_OK;
}

int32_t cube_sphere_send_pumped(pumped_event_info_t nozzle_event){

    int32_t ret = ERROR_OK;

    LOG_MSG_DEBUG("FERP-Cloud: Sending Pumped Event");

    LOG_MSG_DEBUG("Nozzle Event : n_idx = %d, \
        time_stamp = %lu, unit_pricex100 = %d, \
        total_pricex100 = %d, volume_lx1000 = %d, event_id = %lu",
        nozzle_event.n_idx, nozzle_event.time_stamp,
        nozzle_event.unit_pricex100, nozzle_event.total_pricex100, 
        nozzle_event.volume_lx1000, nozzle_event.event_id
    );

    LOG_MSG_DEBUG("Nozzle UUID : %s", _nozzle_config[nozzle_event.n_idx].uuid);
    LOG_MSG_DEBUG("Nozzle Fuel Type : %s", _nozzle_config[nozzle_event.n_idx].fuel_type);
    LOG_MSG_DEBUG("Nozzle Fuel Type String : %s", _nozzle_config[nozzle_event.n_idx].fuel_type_str);
    LOG_MSG_DEBUG("Nozzle Event ID : %s", _nozzle_config[nozzle_event.n_idx].nozzle_id);

    String strJson = "";
    static unsigned long ts_last_more_info = 0;

    // {
    //     "events": [
    //         {
    //             "device": "fbaaaaac-5e3c-4e94-ac57-c22ea3468daf",
    //             "time": "2023-09-28T18:58:07.002Z",
    //             "body": {
    //                 "L": 2,
    //                 "T": "3",
    //                 "P": 800,
    //                 "U": 400
    //             },
    //             "event": "app.fuel/pump-end",
    //             "tags": {
    //                 "test_data": "true"
    //             }
    //         }
    //     ]
    // }

    // typedef struct {
    //     uint8_t n_idx;
    //     uint32_t time_stamp;
    //     uint16_t unit_pricex100;
    //     uint16_t total_pricex100;
    //     uint16_t volume_lx1000;
    // }pumped_event_info_t;    

    JsonDocument  jsonBufferPoints;
    JsonObject points = jsonBufferPoints.add<JsonObject>();
    JsonArray array = points["events"].to<JsonArray>();
    JsonObject root = array.add<JsonObject>();

    root["device"] = String(_nozzle_config[nozzle_event.n_idx].uuid);
    struct timeval now;
    gettimeofday(&now, NULL);
    root["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");

    JsonObject measurements = root.createNestedObject("body");            
        measurements["L"] = nozzle_event.volume_lx1000*0.001;
        measurements["T"] = String(_nozzle_config[nozzle_event.n_idx].fuel_type);
        measurements["P"] = nozzle_event.total_pricex100*0.01;
        measurements["U"] = nozzle_event.unit_pricex100*0.01;
        measurements["ID"] = nozzle_event.event_id;
    root["event"] = "app.fuel/pump-end";
    serializeJson(points, strJson);

    LOG_MSG_DEBUG("Message : %s", strJson.c_str());

    ret = cube_sphere_send_event(strJson);
    if(ret != ERROR_OK)
    {
        LOG_MSG_ERROR("FERP-Cloud: Status Update Failed, HTTP Response code:");
    }

    return ret;
}

int32_t cube_sphere_send_status_updated(startup_info_t startup){

    int32_t ret = ERROR_OK;  

    LOG_MSG_DEBUG("FERP-Cloud: Sending Status Updated Event");

    String strJson = "";

    JsonDocument jsonBufferPoints;
    JsonObject points = jsonBufferPoints.add<JsonObject>();
    JsonArray array = points["events"].to<JsonArray>();     
    JsonObject root1 = array.add<JsonObject>();    

    root1["device"] = String(_network_config.agent_uuid);
    struct timeval now;
    gettimeofday(&now, NULL);
    root1["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
    JsonObject measurements1 = root1.createNestedObject("body");
        measurements1["hw_type"] = startup.device_type;
        measurements1["hw_version"] = startup.board_version;
        measurements1["sw_version"] = startup.fw_version;
        measurements1["local_ip"] = startup.ip_address;
        measurements1["mac"] = startup.mac_address_str;
        measurements1["wifi_ssid"] = startup.ssid;
        measurements1["wifi_password"] = startup.password;
        measurements1["dt_version"] = startup.esp07_fw_version;
        measurements1["sd_status"] = startup.sd_card_status;
        measurements1["sd_size"] = startup.sd_card_size_str;
    root1["event"] = "core/status-updated";

    serializeJson(points, strJson);
    LOG_MSG_DEBUG("Message : %s", strJson.c_str());

    ret = cube_sphere_send_event(strJson);
    if(ret != ERROR_OK)
    {
        LOG_MSG_ERROR("FERP-Cloud: Status Update Failed, HTTP Response code:");
    }

    return ERROR_OK;
}

int32_t cube_sphere_send_startup(startup_info_t startup){

    int32_t ret = ERROR_OK;  
    
    LOG_MSG_DEBUG("FERP-Cloud: Sending Startup Event");

    String strJson = "";

    JsonDocument jsonBufferPoints;
    JsonObject points = jsonBufferPoints.add<JsonObject>();
    JsonArray array = points["events"].to<JsonArray>();     
    JsonObject root1 = array.add<JsonObject>();    

    root1["device"] = String(_network_config.agent_uuid);
    struct timeval now;
    gettimeofday(&now, NULL);
    root1["time"] = timeClient.getFormattedDate(now.tv_sec + 3600*5.5, "+05:30");
    JsonObject measurements1 = root1.createNestedObject("body");
        measurements1["hw_type"] = startup.device_type;
        measurements1["hw_version"] = startup.board_version;
        measurements1["sw_version"] = startup.fw_version;
        measurements1["local_ip"] = startup.ip_address;
        measurements1["mac"] = startup.mac_address_str;
        measurements1["wifi_ssid"] = startup.ssid;
        measurements1["wifi_password"] = startup.password;
        measurements1["dt_version"] = startup.esp07_fw_version;
        measurements1["sd_status"] = startup.sd_card_status;
        measurements1["sd_size"] = startup.sd_card_size_str;
    root1["event"] = "core/startup";

    serializeJson(points, strJson);
    LOG_MSG_DEBUG("Message : %s", strJson.c_str());

    ret = cube_sphere_send_event(strJson);
    if(ret != ERROR_OK)
    {
        LOG_MSG_ERROR("FERP-Cloud: Startup Failed, HTTP Response code:");
    }

    return ERROR_OK;
}

int32_t cube_sphere_send_printed(pumped_event_info_t startup){

    int32_t ret = ERROR_OK;

    String strJson = "";
    static unsigned long ts_last_more_info = 0;

    return ERROR_OK;
}


