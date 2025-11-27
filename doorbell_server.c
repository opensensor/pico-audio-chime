/*****************************************************************************
* Doorbell HTTP Server Implementation
******************************************************************************/

#include "doorbell_server.h"
#include "wifi_config.h"
#include "pico/cyw43_arch.h"
#include "lwip/tcp.h"
#include "lwip/pbuf.h"
#include <string.h>
#include <stdio.h>

// Global callback for doorbell triggers
static doorbell_trigger_callback_t g_doorbell_callback = NULL;

// IP address string buffer
static char ip_address_str[16] = "0.0.0.0";

/******************************************************************************
function: Initialize WiFi and connect to network
return: true if connected successfully, false otherwise
******************************************************************************/
bool wifi_init_and_connect(void)
{
    printf("Initializing WiFi...\n");
    
    // Initialize CYW43 driver
    if (cyw43_arch_init()) {
        printf("ERROR: Failed to initialize WiFi\n");
        return false;
    }
    
    // Enable station mode
    cyw43_arch_enable_sta_mode();
    
    printf("Connecting to WiFi SSID: %s\n", WIFI_SSID);
    
    // Connect to WiFi
    int result = cyw43_arch_wifi_connect_timeout_ms(
        WIFI_SSID, 
        WIFI_PASSWORD, 
        CYW43_AUTH_WPA2_AES_PSK,
        WIFI_CONNECT_TIMEOUT_MS
    );
    
    if (result != 0) {
        printf("ERROR: Failed to connect to WiFi (error %d)\n", result);
        return false;
    }
    
    // Get and display IP address
    struct netif *netif = &cyw43_state.netif[CYW43_ITF_STA];
    snprintf(ip_address_str, sizeof(ip_address_str), 
             "%s", ip4addr_ntoa(netif_ip4_addr(netif)));
    
    printf("WiFi connected!\n");
    printf("IP Address: %s\n", ip_address_str);
    
    return true;
}

/******************************************************************************
function: Get current IP address string
return: IP address as string
******************************************************************************/
const char* get_ip_address(void)
{
    return ip_address_str;
}

/******************************************************************************
function: Set doorbell trigger callback
parameter: callback function to call when doorbell triggered
******************************************************************************/
void set_doorbell_callback(doorbell_trigger_callback_t callback)
{
    g_doorbell_callback = callback;
}

/******************************************************************************
function: Custom HTTP request handler - serves HTML directly from C code
******************************************************************************/
static err_t http_recv_callback(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err)
{
    if (p == NULL) {
        tcp_arg(pcb, NULL);
        tcp_recv(pcb, NULL);
        tcp_err(pcb, NULL);
        tcp_close(pcb);
        return ERR_OK;
    }

    // Acknowledge received data
    tcp_recved(pcb, p->tot_len);

    // Check if this is a GET request
    char *request = (char *)p->payload;

    // Handle doorbell trigger
    if (strncmp(request, "GET /doorbell?type=", 19) == 0) {
        int type = atoi(request + 19);
        if (type >= 0 && type < DOORBELL_COUNT) {
            printf("HTTP Request: Trigger doorbell type %d (%s)\n",
                   type, get_doorbell_name((doorbell_type_t)type));

            if (g_doorbell_callback != NULL) {
                g_doorbell_callback((doorbell_type_t)type);
            }
        }

        // Send simple OK response
        const char *ok_response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 2\r\n"
            "Connection: close\r\n\r\n"
            "OK";
        tcp_write(pcb, ok_response, strlen(ok_response), TCP_WRITE_FLAG_COPY);
        tcp_output(pcb);
    }
    // Handle main page
    else if (strncmp(request, "GET / ", 6) == 0 || strncmp(request, "GET /index", 10) == 0) {
        static char response[4096];
        int len = 0;

        // HTML page
        len += snprintf(response + len, sizeof(response) - len,
            "<!DOCTYPE html><html><head><title>Pico W Doorbell</title>"
            "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
            "<style>"
            "body{font-family:Arial,sans-serif;max-width:900px;margin:20px auto;padding:20px;background:#f5f5f5}"
            "h1{color:#333;text-align:center}"
            ".info{background:#fff;padding:15px;border-radius:8px;margin:20px 0;box-shadow:0 2px 4px rgba(0,0,0,0.1)}"
            ".grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(180px,1fr));gap:10px;margin:20px 0}"
            ".btn{padding:12px;font-size:14px;background:#4CAF50;color:white;border:none;border-radius:6px;cursor:pointer;transition:all 0.2s}"
            ".btn:hover{background:#45a049;transform:translateY(-2px);box-shadow:0 4px 8px rgba(0,0,0,0.2)}"
            ".btn:active{background:#3d8b40;transform:translateY(0)}"
            "</style></head><body>"
            "<h1>🔔 Pico W Doorbell</h1>"
            "<div class=\"info\"><strong>IP:</strong> %s<br><strong>Tones:</strong> %d</div>"
            "<h2>Select Doorbell Tone</h2><div class=\"grid\">",
            ip_address_str, DOORBELL_COUNT);

        // Generate buttons for all doorbells
        for (int i = 0; i < DOORBELL_COUNT && len < sizeof(response) - 200; i++) {
            len += snprintf(response + len, sizeof(response) - len,
                "<button class=\"btn\" onclick=\"trigger(%d)\">%d. %s</button>",
                i, i + 1, get_doorbell_name((doorbell_type_t)i));
        }

        // JavaScript and closing tags
        len += snprintf(response + len, sizeof(response) - len,
            "</div><script>"
            "function trigger(t){"
            "fetch('/doorbell?type='+t).then(r=>r.text()).then(d=>console.log('Triggered:',t)).catch(e=>console.error(e));"
            "}"
            "</script></body></html>");

        // Build HTTP header with content length
        char header[256];
        int header_len = snprintf(header, sizeof(header),
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: %d\r\n"
            "Connection: close\r\n\r\n", len);

        // Send header then body
        tcp_write(pcb, header, header_len, TCP_WRITE_FLAG_COPY);
        tcp_write(pcb, response, len, TCP_WRITE_FLAG_COPY);
        tcp_output(pcb);
    }
    else {
        // 404 for other requests
        const char *not_found =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: 21\r\n"
            "Connection: close\r\n\r\n"
            "<h1>404 Not Found</h1>";
        tcp_write(pcb, not_found, strlen(not_found), TCP_WRITE_FLAG_COPY);
        tcp_output(pcb);
    }

    pbuf_free(p);

    // Close connection after a short delay to ensure data is sent
    tcp_arg(pcb, NULL);
    tcp_recv(pcb, NULL);
    tcp_err(pcb, NULL);
    tcp_close(pcb);

    return ERR_OK;
}

/******************************************************************************
function: Accept callback for new connections
******************************************************************************/
static err_t http_accept_callback(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    if (err != ERR_OK || newpcb == NULL) {
        return ERR_VAL;
    }

    tcp_setprio(newpcb, TCP_PRIO_MIN);
    tcp_recv(newpcb, http_recv_callback);
    tcp_err(newpcb, NULL);

    return ERR_OK;
}

/******************************************************************************
function: Initialize HTTP server with custom TCP handler
******************************************************************************/
void http_server_init(void)
{
    printf("Starting HTTP server on port %d...\n", HTTP_SERVER_PORT);

    // Create TCP listener
    struct tcp_pcb *pcb = tcp_new();
    if (pcb == NULL) {
        printf("ERROR: Failed to create TCP PCB\n");
        return;
    }

    // Bind to port 80
    err_t err = tcp_bind(pcb, IP_ADDR_ANY, HTTP_SERVER_PORT);
    if (err != ERR_OK) {
        printf("ERROR: Failed to bind to port %d (error %d)\n", HTTP_SERVER_PORT, err);
        return;
    }

    // Start listening
    pcb = tcp_listen(pcb);
    tcp_accept(pcb, http_accept_callback);

    printf("HTTP server started!\n");
}

/******************************************************************************
function: Process server events (call in main loop)
******************************************************************************/
void server_process(void)
{
    // Poll the network stack
    cyw43_arch_poll();

    // Small delay to prevent tight loop
    sleep_ms(1);
}


