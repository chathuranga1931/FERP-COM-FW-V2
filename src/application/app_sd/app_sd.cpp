
#include <Arduino.h>
#include <SD.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>

#include "app.h"
#include "hsys_logger.h"
#include "hsys_mutex.h"
#include "hsys_task.h"
#include "hsys_event.h"

#include "bsp/board.h"

#define __TAG__  "APP_SD  "

static bool _is_initialized = false;
static hsys_mutex_handle_t _sd_mutex_handle;
static fp_app_sd_on_event_t _on_event;

// void _app_sd_process(void * arg);
int32_t _lock_sd(uint32_t timeout_ms);
void _unlock_sd(void);

void app_sd_init(fp_app_sd_on_event_t fp_app_sd_on_event, event_table_t * event_table, int32_t priority){
    
    do{

        if(fp_app_sd_on_event == NULL){
            LOG_MSG_DEBUG("app_sd_init: fp_app_sd_on_event is NULL");
            while(1);
        }
        _on_event = fp_app_sd_on_event;

        _sd_mutex_handle = hsys_mutex_create();
        if(_sd_mutex_handle == NULL){
            LOG_MSG_ERROR("Critical Error!. app_sd_init: hsys_mutex_create failed");
            while (1);
        }

        uint8_t ss_pin = board_get_sd_card_ss_pin();
        if(!SD.begin(ss_pin)){
            LOG_MSG_DEBUG("Card Mount Failed");
            break;
        }

        uint64_t size = SD.cardSize();
        uint8_t cardType = SD.cardType();
        if(cardType == CARD_NONE){
            LOG_MSG_DEBUG("No SD card attached");
            break;
        }

        char card_type[20] = {};        
        if(cardType == CARD_MMC){
            sprintf(card_type, "MMC");
        } else if(cardType == CARD_SD){
            sprintf(card_type, "SDSC");
        } else if(cardType == CARD_SDHC){
            sprintf(card_type, "SDHC");
        } else {
            sprintf(card_type, "UNKNOWN");
        }
        LOG_MSG_DEBUG("SD Card Type: %s", card_type);

        uint64_t card_size = SD.cardSize() / (1024 * 1024);
        LOG_MSG_DEBUG("SD Card Size: %ldMB", card_size);

        _is_initialized = true;

        if(_on_event){
            _on_event(APP_SD_EVNT_SD_READY, &card_size);
        }
    }while(false);
}

int32_t _lock_sd(uint32_t timeout_ms){
    if(_sd_mutex_handle){
        return hsys_mutex_try_lock(_sd_mutex_handle, timeout_ms); 
    } 
    return 0;
}

void _unlock_sd(void){
    if(_sd_mutex_handle){
        hsys_mutex_unlock(_sd_mutex_handle);
    }
}

int32_t app_sd_append_line(String file_path, String line, uint32_t timeout_ms){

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
        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            // //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        if(!SD.exists(file_path)){
            // //logger.log_str("No " + file_path + " for reading");
			file = SD.open(file_path, FILE_WRITE);
        }
		else{
			file = SD.open(file_path, FILE_APPEND);
		}

		file.println(line);
		file.close();

        _unlock_sd();

        //logger.log_str("Added a line to startup log : " + line);

    }while(false);
    _unlock_sd();
    return ret;
}

int32_t app_sd_create_file(String file_path, uint32_t timeout_ms){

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
        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        file = SD.open(file_path, FILE_WRITE);

		file.close();
        _unlock_sd();

        
    }while(false);
    _unlock_sd();
    return ret;
}

int32_t app_sd_delete_file(String file_path, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{
        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

        if(!file_path.startsWith("/")){
            file_path = "/" + file_path;
        }

        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        if(!SD.exists(file_path)){
            SD.remove(file_path);
        }
        _unlock_sd();

    }while(false);
    _unlock_sd();
    return ret;
}

int32_t app_sd_write_file(String file_path, String content, uint32_t timeout_ms){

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
        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }
			
            
        file = SD.open(file_path, FILE_WRITE);
        if(file == NULL){
            //logger.log_str("No " + file_path + " for reading");
            break;
        }

		file.println(content);
		file.close();

        _unlock_sd();

        //logger.log_str("Added a line to startup log : " + content);

    }while(false);
    _unlock_sd();
    return ret;
}

int32_t app_sd_read_file(String file_path, String & content, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;
    do{

        if(_is_initialized == false){
            ret = ERROR_APP_NOT_INITIALIZED;
            break;
        }

		if(!file_path.startsWith("/")){
			file_path = "/" + file_path;
        }

        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        bool is_exist = SD.exists(file_path);
        if(!is_exist){
            //logger.log_str("No " + file_path + " for reading");
			break;
        }

        File file = SD.open(file_path);
        if(!file){
            // //logger.log_str("Failed to open " + file_path + " for reading");
			break;
        }

        if(file.size() > 1024){
            LOG_MSG_DEBUG("File size is too large");
            file.close();
            SD.remove(file_path);
			break;
        }

        String fileContent = "";
        if(file.available()){
            fileContent = file.readString();
        }
        file.close();
        _unlock_sd();

		//logger.log_str(fileContent);
        content = fileContent;

	}while(false);

    _unlock_sd();
	return ret;
}

int32_t app_sd_get_next_file_path_in_logs(String * file_path, uint32_t * file_idx, uint32_t timeout_ms){

	int32_t ret = ERROR_OK;
	do{
		static File root;

        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

		if((*file_idx) == 0 || (*file_idx) == 0xFFFFFFFF){
			// LOG_MSG_DEBUG("Restarting from root... ");
			root = SD.open("/Logs");
		}

		if(!root.isDirectory()){
			// LOG_MSG_DEBUG("current root is not a directory, restarting");
			root = SD.open("/Logs");
			break;
		}

		File file = root.openNextFile();
		if(file){
			if(file.isDirectory()){
				(*file_idx)++;
				root = SD.open(file.path());
				// LOG_MSG_DEBUG("New folder found, changing root");
			}
			else{
				*file_path = String(file.path());
				(*file_idx)++;
				// LOG_MSG_DEBUG("File found : " + *file_path);
				// LOG_MSG_DEBUG("File index : " + String(*file_idx));
			}
			file.close();
		}
		else{
			LOG_MSG_DEBUG("File pointer is null, no more files... ");
			(*file_idx) = 0xFFFFFFFF;
			root.close();
			break;
		}

	}while(false);

    _unlock_sd();
	return ret;
}

int32_t app_sd_remove_dir(const char * path, uint32_t timeout_ms){

    int32_t ret = ERROR_OK;

    do
    {        
        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            // //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        if(SD.rmdir(path)){
            LOG_MSG_DEBUG("Dir removed, Success");
        } else {
            LOG_MSG_DEBUG("rmdir failed");
        }

    } while (false);
    
    _unlock_sd();
    return ret;
}

int32_t app_sd_read_line(const char * path, uint32_t line, String * read_line, uint32_t timeout_ms){
	
    int32_t ret = ERROR_OK;
    do{
        int32_t is_locked = _lock_sd(timeout_ms);
        if(is_locked <= 0){
            ret = ERROR_APP_BUSY;
            // //logger.log_str(String(__func__) + " : Failed to lock SD");
            break;
        }

        File file = SD.open(path);
        if(!file){
            LOG_MSG_DEBUG("Failed to open file for reading");
            break;
        }

        if(read_line == NULL){
            break;
        }

        // Serial.print("Read from file: ");
        if(file.available()){
            for(int i=0; i<line; i++){ file.readStringUntil('\r'); }
            *read_line = file.readStringUntil('\r');
        }
        file.close();

    }while(false);

	_unlock_sd();
	return ret;
}













