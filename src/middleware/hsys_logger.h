
/*===================================================.======================================================*/
/*                                             FILE DESCRIPTION												*/
/*==========================================================================================================*/
/**
* @file		: logger.h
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
#ifndef _LOGGER__H_
#define _LOGGER__H_


/*===================================================.======================================================*/
/*												 REFERENCES													*/
/*==========================================================================================================*/
#include <Arduino.h>

#include <stdint.h>
#include <string>

#include "hal_logger_uart.h"

typedef unsigned char byte;

/*===================================================.======================================================*/
/*												DEFINITIONS													*/
/*==========================================================================================================*/
// typedef void (*additional_log_t)(std::string message);
/*===================================================.======================================================*/
/*												   MACROS													*/
/*==========================================================================================================*/
#define TAG_SIZE 8  // Define the desired size of the tag (max 40)
#define STRING_LENGTH(str) ((sizeof(str) -1))
#define CHECK_TAG_SIZE(tag) \
    _Static_assert(STRING_LENGTH(tag) == TAG_SIZE, "Error: tag must be exactly 8 characters!")

#define ANSI_RESET   "\x1b[0m"
#define ANSI_RED     "\x1b[31m"
#define ANSI_GREEN   "\x1b[32m"
#define ANSI_YELLOW  "\x1b[33m"
#define ANSI_BLUE    "\x1b[34m"

#define ERROR_CODE	ANSI_RED 	" ERR" ANSI_RESET " "
#define DEBUG_CODE	ANSI_GREEN 	" DEB" ANSI_RESET " "
#define WARN_CODE	ANSI_YELLOW " WAR" ANSI_RESET " "
#define INFO_CODE	ANSI_BLUE 	" INF" ANSI_RESET " "

// #define LOG_FDETAILS(str) \
// 	logger.log("[" + std::string(__FILENAME__) + "]" + std::string(__LINE__) + str )
// #define LOG_FUNCTION() \
// 	logger.log("[" + std::string(__FILENAME__) + "]" + std::string(__func__))
// #define LOG_MSG(...) sprintf(sprintf_buff, __VA_ARGS__); \
// 	logger.log(sprintf_buff)

	
// #define LOG_FDETAILS(str) \
// logger.log("[" + std::string(__FILENAME__) + "]" + std::string(__LINE__) + str )
// #define LOG_FUNCTION() \
// logger.log("[" + std::string(__FILENAME__) + "]" + std::string(__func__))

// #define LOG_MSG_DEBUG(msg) CHECK_TAG_SIZE(__TAG__); \
// 	logger.log(DEBUG_CODE + std::string(__TAG__) + "] (" + std::to_string(__LINE__) + std::string("): ") + msg)
// #define LOG_MSG_ERROR(msg)  CHECK_TAG_SIZE(__TAG__); \
// 	logger.log(ERROR_CODE + std::string(__TAG__) + "] (" + std::to_string(__LINE__) + std::string("): ") + msg)
// #define LOG_MSG_DEBUG_STR(msg)  CHECK_TAG_SIZE(__TAG__); \
// 	logger.log_str(DEBUG_CODE + String(__TAG__) + "] (" + String(__LINE__) + "): " + msg)
// #define LOG_MSG_ERROR_STR(msg)  CHECK_TAG_SIZE(__TAG__); \
// 	logger.log_str(ERROR_CODE + String(__TAG__) + "] (" + String(__LINE__) + "): " + msg)

#define LOG_MSG_INFO(fmt, ...) \
    CHECK_TAG_SIZE(__TAG__); \
    logger.log(INFO_CODE __TAG__ "  %4d : " fmt , __LINE__, ##__VA_ARGS__)
#define LOG_MSG_DEBUG(fmt, ...) \
    CHECK_TAG_SIZE(__TAG__); \
    logger.log(DEBUG_CODE __TAG__ "  %4d : " fmt , __LINE__, ##__VA_ARGS__)
#define LOG_MSG_ERROR(fmt, ...) \
	CHECK_TAG_SIZE(__TAG__); \
	logger.log(ERROR_CODE __TAG__ "  %4d : " fmt , __LINE__, ##__VA_ARGS__)
#define LOG_DEBUG_BUFFER(msg, buf, len) \
	CHECK_TAG_SIZE(__TAG__); \
	logger.log_no_newline(DEBUG_CODE __TAG__ "  %4d : " "%s" , __LINE__, msg); \
	logger.log_buffer((byte *)buf, len); \
	logger.log_footer()


/*===================================================.======================================================*/
/*											   CLASS DEFINITION 											*/
/*==========================================================================================================*/
class logger_class{
	protected:

	public:
		void init(void);
		void log_buffer(byte * buffer, uint16_t size);
		void log_buffer_(byte * buffer, uint16_t size, char c);
		void log_buffer(byte * buffer, uint16_t size, char c);
		void log_buffer(const char * msg, byte * buffer, uint16_t size);
		// void log_buffer(const std::string str, byte * buffer, uint8_t size);
		void log_uint16_buffer(uint16_t * buffer, uint16_t size);
		void log_buffer_as_uint16(byte * buffer, uint16_t size);
		void log_no_newline(const char *format, ...);
		// void log(std::string str);
		// void log_(std::string str);
		void log(const char *format, ...);
		void log_header(void);
		void log_footer(void);
		// void log_str(String str);
		// void log(const Printable& x);
		// void add_extra_log(additional_log_t additional_log);

	private:
};

/*===================================================.======================================================*/
/*											  GLOBAL VARIABLES 			    								*/
/*==========================================================================================================*/
extern char sprintf_buff[100];
extern logger_class logger;

#endif /* _LOGGER__H_ */
