
#include <Arduino.h>
#include <SPIFFS.h>

#include "app.h"
#include "hsys_logger.h"
#include "hsys_mutex.h"
#include "hsys_task.h"
#include "hsys_event.h"

#define __TAG__  "APP_SPIF"

static bool _is_initialized = false;
static hsys_mutex_handle_t _spiffs_mutex_handle;
static fp_app_spiffs_on_event_t _on_event;
static hsys_task_handle_t app_spiffs_task_handle;
static hsys_eventgroup_handle_t _spiffs_events;

int32_t _lock_spiffs(uint32_t timeout_ms);
void _unlock_spiffs(void);

void app_spiffs_init(fp_app_spiffs_on_event_t fp_app_spiffs_on_event, event_table_t * event_table, int32_t priority){
    
    if(fp_app_spiffs_on_event == NULL){
        LOG_MSG_DEBUG("app_spiffs_init: fp_app_spiffs_on_event is NULL");
    }
    _on_event = fp_app_spiffs_on_event;

    _spiffs_mutex_handle = hsys_mutex_create();
    if(_spiffs_mutex_handle == NULL){
        LOG_MSG_ERROR("Critical Error!. app_spiffs_init: hsys_mutex_create failed");
        while (1);
    }

    // _spiffs_events = hsys_event_group_create();
    // if(_spiffs_events == NULL){
    //     LOG_MSG_ERROR("Critical Error!. app_spiffs_init: hsys_event_group_create failed");
    //     while (1);
    // }

    // if(event_table == NULL){ 
    //     LOG_MSG_ERROR("Critical Error!: event_table is NULL");
    //     while(1);
    // }

    // app_spiffs_task_handle = hsys_task_create(
    //     _app_spiffs_process,  // Task function
    //     "SPIFFS Task",         // Task name
    //     4*1024,                // Stack size
    //     NULL,                  // Parameters
    //     5                      // Priority
    // );

    SPIFFS.begin();    

    LOG_MSG_DEBUG("app_spiffs_init : initialized");

    _is_initialized = true;

    if(_on_event){
        _on_event(APP_SPIFFS_EVNT_SPIFFS_READY, NULL);
    }
}

// void app_spiffs_start(void){
//     if(_is_initialized && _spiffs_events){
//         hsys_event_group_set_bits(_spiffs_events, APP_SPIFFS_EVENTS_READY_TO_START);    
//     }    
// }

// void _app_spiffs_process(void * arg){
        
//     hsys_event_group_wait_bits(_spiffs_events, APP_SPIFFS_EVENTS_READY_TO_START, pdTRUE, pdFALSE, portMAX_DELAY);
    
//     LOG_MSG_DEBUG("[SPIFFS] Task started");
//     time_t last_working_time = 0;
//     int32_t ret = _app_spiffs_load_last_working_time(&last_working_time);
//     if(_on_event){
//         _on_event(APP_SPIFFS_EVNT_LAST_WRK_TIME_READY, (void *)(last_working_time));
//     }

//     while(true){ 
//         uint32_t events_waiting = (
//             APP_SPIFFS_EVENTS_UPDATE_LATEST_TIME
//         );
//         uint32_t app_event_bits = hsys_event_group_wait_bits(_spiffs_events, events_waiting, pdTRUE, pdFALSE, portMAX_DELAY);
        
//         if(app_event_bits & APP_SPIFFS_EVENTS_UPDATE_LATEST_TIME){
//             _app_spiffs_update_last_working_time();
//         }


//     }

//     hsys_task_delete(app_spiffs_task_handle);
// }

int32_t _lock_spiffs(uint32_t timeout_ms){
    if(_spiffs_mutex_handle){
        return hsys_mutex_try_lock(_spiffs_mutex_handle, timeout_ms); 
    } 
    return 0;
}

void _unlock_spiffs(void){
    if(_spiffs_mutex_handle){
        hsys_mutex_unlock(_spiffs_mutex_handle);
    }
}





// int32_t _app_spiffs_load_last_working_time(time_t * time){

//     int32_t ret = ERROR_APP_SPIFF_TIME_READ_FAIL;

//     do{

// 		String filename = FILE_NAME_LAST_ACTIVE_TIME;
// 		String file_path = FOLDER_NAME_FOR_ACTIVE_TIME + filename;
// 		if(!file_path.startsWith("/")){
// 			file_path = "/" + file_path;
//         }

//         int32_t is_locked = _lock_spiffs();
//         if(is_locked <= 0){
//             LOG_MSG_DEBUG("Failed to lock SPIFFS");
//             break;
//         }

//         bool is_exist = SPIFFS.exists(file_path);
//         if(!is_exist){
//             LOG_MSG_DEBUG("No " + file_path + " for reading");
// 			break;
//         }

//         File file = SPIFFS.open(file_path);
//         if(!file){
//             LOG_MSG_DEBUG("Failed to open " + file_path + " for reading");
// 			break;
//         }

//         if(file.size() > 256){
//             SPIFFS.remove(file_path.c_str());
// 			break;
//         }

//         String fileContent = "";
//         if(file.available()){
//             fileContent = file.readString();
//         }
//         file.close();
//         _unlock_spiffs();

// 		LOG_MSG_DEBUG(fileContent);

//         JsonDocument root;
// 		deserializeJson(root, fileContent, DeserializationOption::NestingLimit(20));
//         if(root.containsKey("time")){
//             *time = root["time"].as<long>();
//         }
// 		else{
//             *time = 0;
//             break;
// 		}

//         ret = ERROR_OK;
//         LOG_MSG_DEBUG("time loaded from last working : " + String(*time));

// 	}while(false);

//     _unlock_spiffs();
// 	return ret;
// }

// static struct timeval _last_working_time;
// int32_t app_spiffs_update_last_working_time(struct timeval now){
//     if(_is_initialized && _spiffs_events){
//         _last_working_time = now;
//         hsys_event_group_set_bits(_spiffs_events, APP_SPIFFS_EVENTS_UPDATE_LATEST_TIME);    
//         return ERROR_OK;
//     }

//     return ERROR_FAIL;
// }
// int32_t _app_spiffs_update_last_working_time(){

//     int32_t ret = ERROR_OK;

//     do{
//         JsonDocument root;
//         root["time"] = _last_working_time.tv_sec;

//         String jsonStr;
// 		serializeJson(root, jsonStr);
//         LOG_MSG_DEBUG(jsonStr);

//         String filename = FILE_NAME_LAST_ACTIVE_TIME;
//         String file_path = FOLDER_NAME_FOR_ACTIVE_TIME + filename;

//         int32_t is_locked = _lock_spiffs();
//         if(is_locked <= 0){
//             LOG_MSG_DEBUG(String(__func__) +  " : Failed to lock SPIFFS");
//             break;
//         }

//         File file = SPIFFS.open(file_path, FILE_WRITE);
//         if(!file){
//             LOG_MSG_DEBUG("Failed to open " + file_path + " for writing");
//             break;
//         }

//         if(file.print(jsonStr)){
//             // LOG_MSG_DEBUG("" + file_path + " written");
//         } else {
//             LOG_MSG_DEBUG("" + file_path + " failed");
//         }
//         file.close();

//     }while(false);

//     _unlock_spiffs();
//     return ret;
// }

// int32_t _app_spiffs_create_file_for_startup_config_in_spiffs(void){

//     int32_t ret = ERROR_OK;

//     do{

// 		String filename = FILE_NAME_STARTUP_LOG;
// 		String file_path = FOLDER_NAME_STARTUP_LOG + filename;
// 		if(!file_path.startsWith("/")){
// 			file_path = "/" + file_path;
//         }

// 		File file;
//         int32_t is_locked = _lock_spiffs();
//         if(is_locked <= 0){
//             LOG_MSG_DEBUG(String(__func__) + " : Failed to lock SPIFFS");
//             break;
//         }

//         if(!SPIFFS.exists(file_path)){
//             LOG_MSG_DEBUG("No " + file_path + " for reading");
// 			file = SPIFFS.open(file_path, FILE_WRITE);
//         }
// 		else{
// 			SPIFFS.remove(file_path);
// 			file = SPIFFS.open(file_path);
// 		}
// 		file.close();

//         _unlock_spiffs();
//         LOG_MSG_DEBUG("Created new file for startup logging...");

// 	}while(false);

//     _unlock_spiffs();
// 	return ret;
// }

// static String _startup_log_message = "";
// static uint32_t _startup_log_message_count = 0;
// int32_t add_line_to_startup_config_in_spiffs(String msg){
//     if(_is_initialized && _spiffs_events){
//         _startup_log_message = String(_startup_log_message_count++) + " : " +  msg;
//         hsys_event_group_set_bits(_spiffs_events, APP_SPIFFS_EVENTS_ADD_NEWL_STARTUP);    
//         return ERROR_OK;
//     }
//     return ERROR_FAIL;
// }
// int32_t _add_line_to_startup_config_in_spiffs(){

//     int32_t ret = ERROR_OK;

//     do{

// 		String filename = FILE_NAME_STARTUP_LOG;
// 		String file_path = FOLDER_NAME_STARTUP_LOG + filename;
// 		if(!file_path.startsWith("/"))
// 			file_path = "/" + file_path;

// 		File file;
//         int32_t is_locked = _lock_spiffs();
//         if(is_locked <= 0){
//             LOG_MSG_DEBUG(String(__func__) + " : Failed to lock SPIFFS");
//             break;
//         }

//         if(!SPIFFS.exists(file_path)){
//             LOG_MSG_DEBUG("No " + file_path + " for reading");
// 			file = SPIFFS.open(file_path, FILE_WRITE);
//         }
// 		else{
// 			file = SPIFFS.open(file_path, FILE_APPEND);
// 		}

// 		file.println(_startup_log_message);
// 		file.close();

//         _unlock_spiffs();

//         LOG_MSG_DEBUG("Added a line to startup log : " + _startup_log_message);

// 	}while(false);

//     _unlock_spiffs();
// 	return ret;
// }

int32_t app_spiffs_append_line(String file_path, String line, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{
        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

        if(!file_path.startsWith("/")){
            file_path = "/" + file_path;
        }

		File file;
        int32_t is_locked = _lock_spiffs(timeout_ms);
        if(is_locked <= 0){
            LOG_MSG_ERROR("Failed to lock SPIFFS");
            break;
        }

        if(!SPIFFS.exists(file_path)){
            LOG_MSG_DEBUG("No %s for reading", file_path.c_str());
			file = SPIFFS.open(file_path, FILE_WRITE);
        }
		else{
			file = SPIFFS.open(file_path, FILE_APPEND);
		}

		file.println(line);
		file.close();

        _unlock_spiffs();

        LOG_MSG_DEBUG("Added a line to startup log : %s", line.c_str());

    }while(false);
    _unlock_spiffs();
    return ret;
}

int32_t app_spiffs_create_file(String file_path, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;

    do{
        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

        if(!file_path.startsWith("/")){
            file_path = "/" + file_path;
        }

		File file;
        int32_t is_locked = _lock_spiffs(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            // LOG_MSG_DEBUG_STR(String(__func__) + " : Failed to lock SPIFFS");
            break;
        }

        file = SPIFFS.open(file_path, FILE_WRITE);

		file.close();
        _unlock_spiffs();

        
    }while(false);
    _unlock_spiffs();
    return ret;
}

int32_t app_spiffs_delete_file(String file_path, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{
        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

        if(!file_path.startsWith("/")){
            file_path = "/" + file_path;
        }

        int32_t is_locked = _lock_spiffs(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            // LOG_MSG_DEBUG_STR(String(__func__) + " : Failed to lock SPIFFS");
            break;
        }

        if(!SPIFFS.exists(file_path)){
            SPIFFS.remove(file_path);
        }
        _unlock_spiffs();

    }while(false);
    _unlock_spiffs();
    return ret;
}

int32_t app_spiffs_write_file(String file_path, String content, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{
        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

        if(!file_path.startsWith("/")){
            file_path = "/" + file_path;
        }

		File file;
        int32_t is_locked = _lock_spiffs(timeout_ms);
        if(is_locked <= 0){
            // LOG_MSG_DEBUG_STR(String(__func__) + " : Failed to lock SPIFFS");
            break;
        }
			
            
        file = SPIFFS.open(file_path, FILE_WRITE);
        if(file == NULL){
            // LOG_MSG_DEBUG_STR("No " + file_path + " for reading");
            break;
        }

		file.println(content);
		file.close();

        _unlock_spiffs();

        // LOG_MSG_DEBUG_STR("Added a line to startup log : " + content);

    }while(false);
    _unlock_spiffs();
    return ret;
}

int32_t app_spiffs_read_file(String file_path, String & content, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{

        if(_is_initialized == false){
            LOG_MSG_DEBUG("SPIFFS Not initialized");
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

		if(!file_path.startsWith("/")){
			file_path = "/" + file_path;
        }

        int32_t is_locked = _lock_spiffs(timeout_ms);
        if(is_locked <= 0){
            LOG_MSG_DEBUG("Failed to lock SPIFFS");
            ret = ERROR_APP_BUSY;
            break;
        }

        bool is_exist = SPIFFS.exists(file_path);
        if(!is_exist){
            ret = ERROR_APP_SPIFF_NO_FILE;
            // LOG_MSG_DEBUG_STR("No " + file_path + " for reading");
			break;
        }

        File file = SPIFFS.open(file_path);
        if(!file){
            ret = ERROR_APP_SPIFF_NO_FILE;
            // LOG_MSG_DEBUG_STR("Failed to open " + file_path + " for reading");
			break;
        }

        if(file.size() > 1024){
            LOG_MSG_DEBUG("File size is too large");
            file.close();
            SPIFFS.remove(file_path);
            ret = ERROR_APP_SPIFF_NO_FILE;
			break;
        }

        String fileContent = "";
        if(file.available()){
            fileContent = file.readString();
        }
        file.close();
        _unlock_spiffs();

		// LOG_MSG_DEBUG_STR("File Content : " + fileContent);
        content = fileContent;

	}while(false);

    _unlock_spiffs();
	return ret;
}

// bool hsys_spiffs_open(const char* filepath, void** handler, uint32_t timeout_ms, const char * mode) {
//     LOG_MSG_DEBUG("Opening SPIFFS file: %s", filepath);
//     bool result = false;
    
//     do {
//         if (!filepath || !handler) {
//             LOG_MSG_ERROR("Invalid parameters");
//             break;
//         }

//         int32_t is_locked = _lock_spiffs(timeout_ms);
//         if (is_locked <= 0) {
//             LOG_MSG_ERROR("Failed to lock SPIFFS");
//             break;
//         }

//         String path = filepath;
//         if (!path.startsWith("/")) {
//             path = "/" + path;
//         }

//         File* file = new File();
//         *file = SPIFFS.open(path, mode);
//         if (!*file) {
//             LOG_MSG_ERROR("Failed to open file: %s", filepath);
//             delete file;
//             _unlock_spiffs();
//             break;
//         }

//         *handler = (void*)file;
//         result = true;
//         _unlock_spiffs();

//     } while (false);

//     return result;
// }

// bool hsys_spiffs_read(void* handler, const char content[], size_t* content_size, uint32_t timeout_ms) {
//     LOG_MSG_DEBUG("Reading from SPIFFS file");
//     bool result = false;

//     do {
//         if (!handler || !content_size) {
//             LOG_MSG_ERROR("Invalid parameters");
//             break;
//         }

//         int32_t is_locked = _lock_spiffs(timeout_ms);
//         if (is_locked <= 0) {
//             LOG_MSG_ERROR("Failed to lock SPIFFS");
//             break;
//         }

//         File* file = (File*)handler;
//         if (!file->available()) {
//             LOG_MSG_ERROR("File not available for reading");
//             _unlock_spiffs();
//             break;
//         }

//         *content_size = file->read((uint8_t*)content, *content_size);
//         result = (*content_size > 0);
//         _unlock_spiffs();

//     } while (false);

//     return result;
// }

// bool hsys_spiffs_write(void* handler, const char content[], size_t* content_size, uint32_t timeout_ms) {
//     LOG_MSG_DEBUG("Writing to SPIFFS file");
//     bool result = false;

//     do {
//         if (!handler || !content || !content_size) {
//             LOG_MSG_ERROR("Invalid parameters");
//             break;
//         }

//         int32_t is_locked = _lock_spiffs(timeout_ms);
//         if (is_locked <= 0) {
//             LOG_MSG_ERROR("Failed to lock SPIFFS");
//             break;
//         }

//         File* file = (File*)handler;
//         size_t written = file->write((const uint8_t*)content, *content_size);
//         if (written != *content_size) {
//             LOG_MSG_ERROR("Failed to write complete data");
//             _unlock_spiffs();
//             break;
//         }

//         result = true;
//         _unlock_spiffs();

//     } while (false);

//     return result;
// }

// bool hsys_spiffs_close(void* handler, uint32_t timeout_ms) {
//     LOG_MSG_DEBUG("Closing SPIFFS file");
//     bool result = false;

//     do {
//         if (!handler) {
//             LOG_MSG_ERROR("Invalid handler");
//             break;
//         }

//         int32_t is_locked = _lock_spiffs(timeout_ms);
//         if (is_locked <= 0) {
//             LOG_MSG_ERROR("Failed to lock SPIFFS");
//             break;
//         }

//         File* file = (File*)handler;
//         file->close();
//         delete file;
        
//         result = true;
//         _unlock_spiffs();

//     } while (false);

//     return result;
// }

bool hsys_spiffs_write(file_operation_config_t * config) {

    LOG_MSG_DEBUG("Writing to SPIFFS file: %s", config->filepath);
    bool result = false;

    do {
        if (!config || !config->filepath || !config->content || !config->content_size) {
            LOG_MSG_ERROR("Invalid parameters");
            break;
        }

        LOG_MSG_DEBUG("SPIFFS write config: filepath=%s, mode=%s, content_size=%zu", 
                      config->filepath, config->mode, *config->content_size);
    
        LOG_MSG_DEBUG("SPIFFS write content: %s", config->content);              

        int32_t is_locked = _lock_spiffs(config->timeout_ms);
        if (is_locked <= 0) {
            LOG_MSG_ERROR("Failed to lock SPIFFS");
            break;
        }

        String path = config->filepath;
        if (!path.startsWith("/")) {
            path = "/" + path;
        }

        File file = SPIFFS.open(path, config->mode);
        if (!file) {
            LOG_MSG_ERROR("Failed to open file: %s", config->filepath);
            _unlock_spiffs();
            break;
        }

        size_t written = file.write((const uint8_t*)config->content, *config->content_size);
        file.close();
        
        if (written != *config->content_size) {
            LOG_MSG_ERROR("Failed to write complete data");
            _unlock_spiffs();
            break;
        }

        result = true;
        _unlock_spiffs();

    } while (false);

    return result;
}

bool hsys_spiffs_read(file_operation_config_t* config) {

    LOG_MSG_DEBUG("Reading from SPIFFS file: %s", config->filepath);
    bool result = false;

    do {
        if (!config || !config->filepath || !config->content || !config->content_size) {
            LOG_MSG_ERROR("Invalid parameters");
            break;
        }
        
        LOG_MSG_DEBUG("SPIFFS write config: filepath=%s, mode=%s, content_size=%zu", 
                      config->filepath, config->mode, *config->content_size);

        int32_t is_locked = _lock_spiffs(config->timeout_ms);
        if (is_locked <= 0) {
            LOG_MSG_ERROR("Failed to lock SPIFFS");
            break;
        }

        String path = config->filepath;
        if (!path.startsWith("/")) {
            path = "/" + path;
        }

        if (!SPIFFS.exists(path)) {
            LOG_MSG_ERROR("File does not exist: %s", config->filepath);
            _unlock_spiffs();
            break;
        }

        File file = SPIFFS.open(path, "r");
        if (!file) {
            LOG_MSG_ERROR("Failed to open file: %s", config->filepath);
            _unlock_spiffs();
            break;
        }

        if (file.size() > *config->content_size) {
            LOG_MSG_ERROR("Buffer too small for file content");
            file.close();
            _unlock_spiffs();
            break;
        }

        size_t read_size = file.read((uint8_t*)config->content, *config->content_size);
        file.close();
        
        if (read_size == 0) {
            LOG_MSG_ERROR("Failed to read file content");
            _unlock_spiffs();
            break;
        }
        
        LOG_MSG_DEBUG("SPIFFS read content: %s", config->content);  

        *config->content_size = read_size;
        result = true;
        _unlock_spiffs();

    } while (false);

    return result;
}


