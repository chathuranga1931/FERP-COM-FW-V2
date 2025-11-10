/**
 * @file .h
 * @author 
 * @Date 2020-01-11
 * @Description	
 * @version 1.0
 * @note Initial draft
 **/

#ifndef __USER_CONFIG_H__
#define __USER_CONFIG_H__
/*===================================================.======================================================*/
/*                                              DEFINITIONS                                                 */
/*==========================================================================================================*/
#ifndef TRUE
#define TRUE		(1)
#endif

#ifndef FALSE
#define FALSE		(0)
#endif


#define ERROR_OK                    (0)
#define ERROR_FAILED                (-1)
#define ERR_CONFIG_OFFSET           (100)


#ifdef TEST_DEVICE
#define CONFIG_CLOUD_PUSH_RETRY_DELAY_AFTER_LAST_FAIL		    (15000)	//in milli seconds
#define CONFIG_MAX_RETRANSMISSION_FAILED_COUNT                  (20)
#define CONFIG_CLOUD_PUSH_RETRY_DELAY_AFTER_N_RETRIES_FAILED    (15*60000)	//in milli seconds
#define LOG_ENABLED		(TRUE)
#define LOGGER_UART		(Serial)
#else
#define LOG_ENABLED		        (TRUE)
#define LOGGER_UART		        (Serial)
#define LOG_UART_BAUDRATE       (115200)
#define CONFIG_CLOUD_PUSH_RETRY_DELAY_AFTER_LAST_FAIL		    (60000)	//in milli seconds
#define CONFIG_MAX_RETRANSMISSION_FAILED_COUNT                  (20)
#define CONFIG_CLOUD_PUSH_RETRY_DELAY_AFTER_N_RETRIES_FAILED    (15*60000)	//in milli seconds
#endif

#define NOZZEL_EVENT_QUE_SIZE		(20)
#define PRINTING_EVENT_QUE_SIZE		(2)

#define MQTT_HOST_TYPE_IP   (0)
#define MQTT_HOST_TYPE_URL  (1)

#define PRINT_EVENT_QUE_SIZE		(10)
#define SIZE_OF_MQTT_HOST		    (256)
#define DEFAULT_MQTT_PORT	    	                (1883)
#define ORACLE_MQTT_HOST                            "144.24.156.245\0"
#define DEFAULT_MQTT_HOST		                    ORACLE_MQTT_HOST /*("broker.emqx.io")*/
#define DEFAULT_MQTT_HOST_TYPE                      (MQTT_HOST_TYPE_URL) 
#define DEFAULT_DEVICE_GROUP                        ("none")  



#define SIZE_OF_NTWK_BASE_URL 	   (255)
#define SIZE_OF_NTWK_ACCESS_TOKEN	(50)
#define SIZE_OF_WIFI_SSID			(50)
#define SIZE_OF_WIFI_PASSWORD		(50)
#define SIZE_OF_SECRET			   (255)
#define SIZE_OF_UUID				(50)
#define SIZE_OF_NOZZELID			(10)
#define SIZE_OF_FUEL_TYPE			(10)
#define SIZE_OF_MAC					(25)
#define SIZE_OF_RESET_REASON		(20)
#define SIZE_OF_ESP07_FW_VERSION	(20)
#define SIZE_OF_IPADDRESS			(25)
#define SIZE_OF_FUEL_TYPE_STR		(35)
#define SIZE_OF_PRINTER_ROW_CHARS	(36)	//Max size is 35 + 1(Null termination)
#define SIZE_OF_MQTT_HOST		    (256)
#define SIZE_OF_MQTT_TOPIC		    (50)
#define SIZE_OF_DEVICE_TYPE         (64)
#define SIZE_OF_DEVICE_GROUP        (64)
#define SIZE_OF_BASE_TOPIC          (128)
#define SIZE_OF_ENCRYPTION_KEY      (32)
#define SIZE_OF_MAX_DEFAULT_STRING  (256)
#define SIZE_OF_IP_ADDRESS          (64)
#define SIZE_OF_STATUS_WORD_STR     (5)
#define SIZE_OF_INT_STR             (25)
#define SIZE_OF_VERSION_STR         (25)
#define SIZE_OF_VERSION_STR         (25)
#define SIZE_OF_MAC_ADDRESS         (25)

#define NO_NOZZELS      (2)
#define BACKUP_DURATION_FOR_RETRANSMIT_FILES_IN_DAYS        (30)
#define SIZE_OF_MQTT_NOTIF_TOPIC                            (256)

#define USER_CONFIG_IDLE_TIME_DELAY_IN_MIN                  (15)
#define USER_MAX_NO_WIFI_CONNECT_RETRY_COUNT                (10)

#define USE_API_TO_GET_DEVICE_INFO                          (1) //1 true, 0 false, and web page will enabled to update the values

#define PRINTER_DELAY_TIME_MS                               (4000)

#endif //__USER_CONFIG_H__