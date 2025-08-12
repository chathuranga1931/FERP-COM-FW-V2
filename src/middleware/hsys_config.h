
#ifndef HSYS_CONFIG_H
#define HSYS_CONFIG_H

#include <stdint.h>
#include <stdbool.h>
#include <string>

#include "hsys_type.h"

#include "user_config.h"

#ifndef ERR_CONFIG_OFFSET
#error "Define ERR_CONFIG_OFFSET"
#endif

#ifndef ERROR_OK
#error "Define ERROR_OK"
#endif

#define CONFIG_SUCCESS 		    (ERROR_OK)
#define CONFIG_UNINTIALIZED	    (ERR_CONFIG_OFFSET + 0)
#define CONFIG_NULL       	    (ERR_CONFIG_OFFSET + 1)

typedef struct{
	char name[32];
	hsys_type_t type;
	void * p_global_value;
	uint32_t max_length;
}config_t;

typedef struct{
    uint16_t config_size;       //no of configurations available
    config_t * table;
}config_init_t;

typedef struct {
	bool is_initialized;
    uint16_t config_size;       //no of configurations available
    config_t * table;
}config_handle_t;

int32_t hsys_config_init(config_init_t config_init, config_handle_t * config_hndl);
int32_t hsys_config_convert_to_json(config_handle_t * config_hndl, std::string * json_string);
int32_t hsys_config_load_from_json(config_handle_t * config_hndl, std::string json_string);

#endif //HSYS_CONFIG_H
