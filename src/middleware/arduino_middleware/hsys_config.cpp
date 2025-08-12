
#include <ArduinoJson.h>

#include "hsys_config.h"

#include "hsys_logger.h"

#define __TAG__  "HS_CONF "

#define EXEC_IF_NOT_NULL(x, ...) 		((x != NULL) ? x(__VA_ARGS__) : CONFIG_NULL)
#define EXEC_IF_NOT_NULL_RET(y,x, ...) 		((x != NULL) ? y = x(__VA_ARGS__) : y = CONFIG_NULL)
#define EXEC_IF_NOT_NULL_RET_BREAK(z,y,x, ...) 		\
    if(x){ \
        y = x(__VA_ARGS__); \        
    } else { \
        z = CONFIG_NULL;\
        break;\ 
    }
#define EXEC_IF_NOT_NULL_BREAK(z,x, ...) 		\
    if(x){ \
        x(__VA_ARGS__); \        
    } else { \
        z = CONFIG_NULL;\
        break;\ 
    }

int32_t hsys_config_init(config_init_t config_init, config_handle_t * config_hndl){

    if(config_hndl == nullptr){
        return CONFIG_NULL;
    }

    if(config_init.table == nullptr){
        return CONFIG_NULL;
    }

    if(config_init.config_size == 0){
        return CONFIG_NULL;
    }

    config_hndl->config_size = config_init.config_size;
    config_hndl->table = config_init.table;    

    config_hndl->is_initialized = true;
    return 0;
}

int32_t hsys_config_convert_to_json(config_handle_t * config_hndl, std::string * _serialized_json){
    
    int32_t ret = CONFIG_SUCCESS;

    do{
        if(config_hndl == nullptr){
            ret = CONFIG_NULL;
            break;
        }

        if(!config_hndl->is_initialized){
            ret = CONFIG_UNINTIALIZED;  
            break;
        }

        JsonDocument root;

        // LOG_MSG_DEBUG(std::string(__func__) + ":" + std::to_string(__LINE__));
        for(int i=0; i<config_hndl->config_size; i++){            
            switch (config_hndl->table[i].type){
                case HSYS_TYPE_STRING:
                    root[config_hndl->table[i].name] = (char *)(config_hndl->table[i].p_global_value);
                    // LOG_MSG_DEBUG("%s: %s", config_hndl->table[i].name, (char *)(config_hndl->table[i].p_global_value));
                    break;
                case HSYS_TYPE_UINT32:
                    root[config_hndl->table[i].name] = std::to_string(*((uint32_t *)(config_hndl->table[i].p_global_value)));
                    // LOG_MSG_DEBUG("%s: %d", config_hndl->table[i].name, *((uint32_t *)(config_hndl->table[i].p_global_value)));
                    break;
                case HSYS_TYPE_BOOL:
                    root[config_hndl->table[i].name] = (bool)(*((bool *)(config_hndl->table[i].p_global_value)));
                    // LOG_MSG_DEBUG("%s: %d", config_hndl->table[i].name, *((bool *)(config_hndl->table[i].p_global_value)));
                    break;
                default:
                    break;
            }
        }

        // LOG_MSG_DEBUG(std::string(__func__) + ":" + std::to_string(__LINE__));
        std::string serialized_json;
        serialized_json.resize(2048); 
        size_t len = serializeJson(root, &serialized_json[0], serialized_json.size());
        *_serialized_json = serialized_json; 
        (*_serialized_json).resize(len);   
        // LOG_MSG_DEBUG(std::string(__func__) + ":" + std::to_string(__LINE__));

    }while(false);

    return ret; 
}

int32_t hsys_config_load_from_json(config_handle_t * config_hndl, std::string json_string) {

    int32_t ret = ERROR_OK;

    do{

        if(config_hndl == nullptr){
            ret = CONFIG_NULL;
            break;
        }

        if(!config_hndl->is_initialized){
            ret = CONFIG_UNINTIALIZED;  
            break;
        }

		JsonDocument root;
        deserializeJson(root, json_string, DeserializationOption::NestingLimit(20));
        
        String value = "";
        bool value_bool = false;

        for(int i=0; i<config_hndl->config_size; i++){
            switch(config_hndl->table[i].type){
                case HSYS_TYPE_UINT32:
					if(root.containsKey(config_hndl->table[i].name)){
                        String value = root[config_hndl->table[i].name].as<String>();
                        *((uint32_t *)(config_hndl->table[i].p_global_value)) = value.toInt();                   
                        // LOG_MSG_DEBUG("%s : %s, %d", config_hndl->table[i].name , value, config_hndl->table[i].p_global_value);
                    }
                    break;
                case HSYS_TYPE_STRING:
 					if(root.containsKey(config_hndl->table[i].name)){
						String str_value = root[config_hndl->table[i].name].as<String>();
						memset( (char *)(config_hndl->table[i].p_global_value) , 0, config_hndl->table[i].max_length);
						str_value.toCharArray((char *)(config_hndl->table[i].p_global_value), config_hndl->table[i].max_length, 0);
                        // LOG_MSG_DEBUG("%s : %s, %s", config_hndl->table[i].name , value, config_hndl->table[i].p_global_value);
					}
                    break;
                case HSYS_TYPE_BOOL:                    
					if(root.containsKey(config_hndl->table[i].name)){
                        bool value = root[config_hndl->table[i].name].as<bool>();
                        *((bool *)(config_hndl->table[i].p_global_value)) = value;
                        // LOG_MSG_DEBUG("%s : %d, %d", config_hndl->table[i].name , value, config_hndl->table[i].p_global_value);
                    }
                    break;
                default:
                    break;
            }
        }
        
	}while(false);

    return ret;
}