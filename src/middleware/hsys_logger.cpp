/*===================================================.======================================================*/
/*                                             FILE DESCRIPTION												*/
/*==========================================================================================================*/
/**
* @file		: logger.c
* @author	: ChathurangaD
* @date		: 29 May 2019
*
* @brief	: Act as a logger to any level of implementation. 
*
* This implements the wrapper functions to hardware layer logger api, like file logging or 
* serial port logging. 
* 
*
* @note		: Initial draft,
*			  at this moment, logging is routed all the log messages to uart.
*/

/*===================================================.======================================================*/
/*												 REFERENCES													*/
/*==========================================================================================================*/
#include <string>
#include "hsys_logger.h"

/*===================================================.======================================================*/
/*                                           PRIVATE VARIABLES                                              */
/*==========================================================================================================*/
logger_class logger;
char sprintf_buff[100];
logger_uart log_uart;
bool additional_log_enabled = false;
// additional_log_t _additional_log;

/*===================================================.======================================================*/
/*										PUBLIC FUNCTIONS IMPLEMENTATION										*/
/*==========================================================================================================*/
/**
* @name		: log
* @brief	: Pass the string to lower level.
*
* @param	: String
* @return	: void
**/
// void logger_class::log(std::string str){
//     log_header();
// 	log_uart.print_str(str);	
// 	if(additional_log_enabled && _additional_log){
// 		_additional_log(str);
// 	}
// 	log_footer();
// }

#include "hsys_mutex.h"

hsys_mutex_handle_t os_lock_log = NULL;
char buf[1024];  // Buffer for formatted log message (adjust size as needed)

void logger_class::init()
{
	os_lock_log = hsys_mutex_create();    
}


void logger_class::log(const char *format, ...) {

	hsys_mutex_lock(os_lock_log);
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);  // Format the string safely
    va_end(args);

    log_header();
    log_uart.print_str(buf);  // Assuming log_uart.print_str() accepts const char*
    // if (additional_log_enabled && _additional_log) {
    //     _additional_log(buf);
    // }
    log_footer();
	hsys_mutex_unlock(os_lock_log);
}

void logger_class::log_no_newline(const char *format, ...) 
{
	hsys_mutex_lock(os_lock_log);
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);  // Format the string safely
    va_end(args);
    log_header();
    log_uart.print_str(buf);
	hsys_mutex_unlock(os_lock_log);
}
	

// void logger_class::log_str(String str){
//     log_header();
// 	log_uart.print(str.c_str());	
// 	log_footer();
// }

// void logger_class::log_(std::string str){
// 	log_uart.print_str(str);
// 	if(additional_log_enabled && _additional_log){
// 		_additional_log(str);
// 	}
// }

void logger_class::log_header(){

	static char header[20];	
	static uint32_t logIdx = 0;
	sprintf(header, "%6ld %4d", millis(), logIdx++);
	if(logIdx > 9999) logIdx = 0;
	
	log_uart.print_char_buff(header);
	// log_uart.print_str("[HS]");
	// if(additional_log_enabled && _additional_log){
	// 	_additional_log("[HS] ");
	// }
}

void logger_class::log_footer(){
	log_uart.print_char_buff("\r\n");
	// if(additional_log_enabled && _additional_log){
	// 	_additional_log("\r\n\0");
	// }
}


// void logger_class::log(const Printable& x){
//     log_header();
// 	log_uart.print(x);
// 	log_footer();
// }

void logger_class::log_buffer(const char * msg, byte * buffer, uint16_t size)
{
	if(buffer == NULL) return;
    
	log_header();
	log_uart.print_str(msg);
	char tmp_buff[7];

	for (uint16_t i = 0; i < size; i++)
	{
		sprintf(tmp_buff, "%02X%c%c", buffer[i], ' ', '\0');
		log_uart.print_str(tmp_buff);
	}
	
	log_footer();
}

/**
 * @name		: log_buffer
 * @brief	: Convert byte buffer into HEX formated std::string and pass
 *			  to lower layer.
 *
 * @param	: byte *, pointer to data buffer that need to be logger.
 * @param	: uint8_t, size of the buffer that need to be logged.
 * @return	: void
 **/
void logger_class::log_buffer(byte * buffer, uint16_t size){

	if(buffer == NULL) return;
	char tmp_buff[7];
	for (uint16_t i = 0; i < size; i++){
		sprintf(tmp_buff, "%02X%c%c", buffer[i], ' ', '\0');
		log_uart.print_str(tmp_buff);
	}	
}

void logger_class::log_buffer_(byte * buffer, uint16_t size, char c){

	if(buffer == NULL) return;
	char tmp_buff[7];
	for (uint16_t i = 0; i < size; i++){
		sprintf(tmp_buff, "%02X%c%c", buffer[i], ' ', '\0');
		log_uart.print_str(tmp_buff);
	}
}

// void logger_class::log_buffer(const std::string str, uint8_t * buffer, uint8_t size){

// 	if(buffer == NULL) return;
//     log_header();
// 	log_uart.print_str(str);
// 	char tmp_buff[7];
// 	for (uint8_t i = 0; i < size; i++){
// 		sprintf(tmp_buff, "%02X%c%c", buffer[i], ' ', '\0');
// 		log_uart.print(tmp_buff);
// 	}
// 	log_footer();
// }


void logger_class::log_buffer(byte * buffer, uint16_t size, char c){

	if(buffer == NULL) return;
    log_header();
	char tmp_buff[7];
	for (uint16_t i = 0; i < size; i++){
		sprintf(tmp_buff, "%02X%c%c", buffer[i], c,'\0');
		log_uart.print_str(tmp_buff);
	}
	log_footer();
}

void logger_class::log_uint16_buffer(uint16_t * buffer, uint16_t size){

	if(buffer == NULL) return;
    log_header();
	char tmp_buff[10];
	for (uint16_t i = 0; i < size; i++){
		sprintf(tmp_buff, "%04X %c", buffer[i], '\0');
		log_uart.print_str(tmp_buff);
	}
	log_footer();
}

void logger_class::log_buffer_as_uint16(byte * buffer, uint16_t size){

	if(buffer == NULL) return;
    log_header();
	char tmp_buff[7];
	for (uint16_t i = 0; i < size; i+=2){
		sprintf(tmp_buff, "%02X%02X %c", buffer[i+1],buffer[i], '\0');
		log_uart.print_str(tmp_buff);
	}
	log_footer();
}

// void logger_class::add_extra_log(additional_log_t additional_log){
//     if(additional_log){
// 		_additional_log = additional_log;
// 		additional_log_enabled = true;
// 	}
// }
