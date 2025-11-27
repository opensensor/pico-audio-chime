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

#ifndef _PICO_AUDIO_DATA_H
#define _PICO_AUDIO_DATA_H

#include "pico/types.h"
#include "hardware/pio.h"

#define PICO_AUDIO_FREQ 40000
#define PICO_AUDIO_COUNT 2
#define PICO_AUDIO_DATA_PIN 26
#define PICO_AUDIO_CLOCK_PIN_BASE 27
#define PICO_AUDIO_PIO 0
#define PICO_AUDIO_SM 0

// Doorbell tone types
typedef enum {
    DOORBELL_DING_DONG = 0,      // Classic two-tone chime (E5→C5)
    DOORBELL_WESTMINSTER = 1,    // Westminster/Big Ben chime (8 notes)
    DOORBELL_SIMPLE_DING = 2,    // Single high note (A5)
    DOORBELL_TRIPLE_CHIME = 3,   // Three ascending notes (C5→E5→G5)
    DOORBELL_ALERT = 4,          // Quick alternating high-low (A5/F5)
    DOORBELL_TUBULAR_BELLS = 5,  // Tubular bells melody (Mike Oldfield)
    DOORBELL_ASCENDING = 6,      // Ascending musical scale (C4→C5)
    DOORBELL_DESCENDING = 7,     // Descending musical scale (C5→C4)
    DOORBELL_JINGLE = 8,         // Jingle Bells melody
    DOORBELL_BUZZER = 9,         // Harsh buzzer sound
    DOORBELL_STAR_WARS = 10,     // Star Wars Imperial March
    DOORBELL_BACH = 11,          // Bach Toccata and Fugue in D minor
    DOORBELL_BEATLES = 12,       // Beatles - Let It Be
    DOORBELL_MARIO = 13,         // Super Mario Bros theme
    DOORBELL_ZELDA = 14,         // Legend of Zelda secret sound
    DOORBELL_TETRIS = 15,        // Tetris theme
    DOORBELL_PINK_PANTHER = 16,  // Pink Panther theme
    DOORBELL_MISSION_IMPOSSIBLE = 17, // Mission Impossible theme
    DOORBELL_HARRY_POTTER = 18,  // Harry Potter Hedwig's Theme
    DOORBELL_GAME_OF_THRONES = 19, // Game of Thrones theme
    DOORBELL_NOKIA = 20,         // Nokia ringtone
    DOORBELL_HAPPY_BIRTHDAY = 21, // Happy Birthday song
    DOORBELL_FUR_ELISE = 22,     // Beethoven - Für Elise
    DOORBELL_ENTERTAINER = 23,   // Scott Joplin - The Entertainer
    DOORBELL_TAKE_ON_ME = 24,    // A-ha - Take On Me
    DOORBELL_COUNT = 25          // Total number of doorbells
} doorbell_type_t;

// Doorbell tone structure: {frequency_hz, duration_ms} pairs, terminated by {0, 0}
typedef struct {
    uint16_t frequency;
    uint16_t duration_ms;
} tone_step_t;

extern const tone_step_t doorbell_ding_dong[];
extern const tone_step_t doorbell_westminster[];
extern const tone_step_t doorbell_simple_ding[];
extern const tone_step_t doorbell_triple_chime[];
extern const tone_step_t doorbell_alert[];
extern const tone_step_t doorbell_tubular_bells[];
extern const tone_step_t doorbell_ascending[];
extern const tone_step_t doorbell_descending[];
extern const tone_step_t doorbell_jingle[];
extern const tone_step_t doorbell_buzzer[];
extern const tone_step_t doorbell_star_wars[];
extern const tone_step_t doorbell_bach[];
extern const tone_step_t doorbell_beatles[];
extern const tone_step_t doorbell_mario[];
extern const tone_step_t doorbell_zelda[];
extern const tone_step_t doorbell_tetris[];
extern const tone_step_t doorbell_pink_panther[];
extern const tone_step_t doorbell_mission_impossible[];
extern const tone_step_t doorbell_harry_potter[];
extern const tone_step_t doorbell_game_of_thrones[];
extern const tone_step_t doorbell_nokia[];
extern const tone_step_t doorbell_happy_birthday[];
extern const tone_step_t doorbell_fur_elise[];
extern const tone_step_t doorbell_entertainer[];
extern const tone_step_t doorbell_take_on_me[];

extern const tone_step_t* doorbell_tones[];
extern const char* doorbell_names[];

extern const uint16_t tones[3][8];
extern const uint8_t Happy_birthday[];

extern const int16_t sine_wave_table[];

#endif //_PICO_AUDIO_DATA_H
