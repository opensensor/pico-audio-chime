/*****************************************************************************
* |	This version:   V1.0
* | Date        :   2021-04-20
* | Info        :   
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/

#include "audio_pio.h"
#include "doorbell_server.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Uncomment to enable WiFi server mode, comment out for demo mode
#define WIFI_SERVER_MODE

// Global audio samples
static int32_t *g_samples = NULL;
static int32_t *g_samples_vol = NULL;
static volatile bool g_doorbell_playing = false;



/******************************************************************************
function: Doorbell trigger callback from HTTP server
******************************************************************************/
void doorbell_trigger_handler(doorbell_type_t type)
{
    if (g_doorbell_playing) {
        printf("Doorbell already playing, ignoring request\n");
        return;
    }

    g_doorbell_playing = true;
    printf("Playing doorbell: %s\n", get_doorbell_name(type));
    play_doorbell(g_samples_vol, type);
    g_doorbell_playing = false;
}

int main()
{
    // Initialize stdio for USB serial output (for debugging)
    stdio_init_all();

    printf("\n=== Pico W Doorbell ===\n");

    // Initialize audio
    pio_init();
    g_samples = (int32_t *)data_treating(sine_wave_table, 256);

    // Set volume to 60%
    g_samples_vol = (int32_t *)Volume_32((int16_t *)g_samples, 256, 60);

#ifdef WIFI_SERVER_MODE
    printf("Mode: WiFi Server\n\n");

    // Initialize WiFi and connect
    if (!wifi_init_and_connect()) {
        printf("Failed to connect to WiFi. Halting.\n");
        while(1) {
            sleep_ms(1000);
        }
    }

    // Initialize HTTP server
    http_server_init();

    // Set doorbell callback
    set_doorbell_callback(doorbell_trigger_handler);

    printf("\n=== Server Ready ===\n");
    printf("Access the doorbell at: http://%s/\n", get_ip_address());
    printf("API endpoint: http://%s/doorbell?type=0-24 (%d tones)\n\n", get_ip_address(), DOORBELL_COUNT);

    // Main server loop
    while (true) {
        server_process();
    }

#else
    printf("Mode: Demo (cycling through all tones)\n\n");

    // Demo mode - cycle through all doorbell tones
    while (true)
    {
        for(doorbell_type_t db = 0; db < DOORBELL_COUNT; db++)
        {
            printf("Playing doorbell %d: %s\n", db + 1, get_doorbell_name(db));
            play_doorbell(g_samples_vol, db);
            sleep_ms(2000);
        }

        printf("\n--- Restarting demo ---\n\n");
        sleep_ms(3000);
    }
#endif

    // Cleanup (never reached)
    free_32(g_samples_vol);
    free_32(g_samples);
    return 0;
}
