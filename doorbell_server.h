/*****************************************************************************
* Doorbell HTTP Server for Pico W
* 
* Provides WiFi connectivity and HTTP endpoints to trigger doorbell sounds
******************************************************************************/

#ifndef _DOORBELL_SERVER_H
#define _DOORBELL_SERVER_H

#include "pico/stdlib.h"
#include "audio_pio.h"

// Server configuration
#define HTTP_SERVER_PORT 80

// WiFi and server initialization
bool wifi_init_and_connect(void);
void http_server_init(void);

// Doorbell trigger callback - called when HTTP request received
typedef void (*doorbell_trigger_callback_t)(doorbell_type_t type);
void set_doorbell_callback(doorbell_trigger_callback_t callback);

// Server processing - call this in main loop
void server_process(void);

// Get current IP address (after WiFi connected)
const char* get_ip_address(void);

#endif //_DOORBELL_SERVER_H

