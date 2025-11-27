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

#include "audio_data.h"

const uint16_t tones[3][8] =
{
	{ 0xff , 131 , 147 , 165 , 175 , 196 , 220 , 247 },
	{ 0xff , 262 , 294 , 330 , 349 , 392 , 440 , 494 },
	{ 0xff , 524 , 988 , 660 , 698 , 784 , 880 , 988 },
};

const uint8_t Happy_birthday[] =
{
	6,1,3,  5,1,1,  3,1,2,  5,1,2,  1,2,2,  6,1,1,  5,1,1,  6,1,4,  3,1,1,
	5,1,1,  6,1,1,  5,1,2,  3,1,2,  1,1,1,  6,0,1,  5,1,1,  3,1,1,  2,1,4,
	2,1,3,  3,1,1,  5,1,2,  5,1,1,  6,1,1,  3,1,2,  2,1,2,  1,1,4,  5,1,4,
	3,1,1,  2,1,1,  1,1,1,  6,0,1,  1,1,1,  5,0,8,  0
};

//=============================================================================
// DOORBELL TONES
// Format: {frequency_hz, duration_ms} pairs, terminated by {0, 0}
//=============================================================================

// 1. Classic Ding-Dong - The most common doorbell sound
const tone_step_t doorbell_ding_dong[] = {
    {659, 400},    // E5 - Ding
    {523, 600},    // C5 - Dong
    {0, 0}         // End marker
};

// 2. Westminster Chime - Big Ben style (simplified 4-note version)
const tone_step_t doorbell_westminster[] = {
    {392, 500},    // G4
    {330, 500},    // E4
    {349, 500},    // F4
    {262, 800},    // C4 (longer)
    {0, 200},      // Pause
    {262, 500},    // C4
    {349, 500},    // F4
    {392, 500},    // G4
    {330, 800},    // E4 (longer)
    {0, 0}         // End marker
};

// 3. Simple Ding - Single pleasant high note
const tone_step_t doorbell_simple_ding[] = {
    {880, 150},    // A5 - Quick attack
    {880, 700},    // A5 - Sustain
    {0, 0}         // End marker
};

// 4. Triple Chime - Three ascending notes
const tone_step_t doorbell_triple_chime[] = {
    {523, 300},    // C5
    {0, 50},       // Brief pause
    {659, 300},    // E5
    {0, 50},       // Brief pause
    {784, 500},    // G5 (longer final note)
    {0, 0}         // End marker
};

// 5. Two-Tone Alert - Quick alternating pattern
const tone_step_t doorbell_alert[] = {
    {880, 150},    // A5
    {698, 150},    // F5
    {880, 150},    // A5
    {698, 150},    // F5
    {880, 200},    // A5 (slightly longer)
    {698, 300},    // F5 (longer end)
    {0, 0}         // End marker
};

// 6. Tubular Bells - Mike Oldfield inspired
const tone_step_t doorbell_tubular_bells[] = {
    {659, 400},    // E5
    {587, 400},    // D5
    {523, 400},    // C5
    {494, 400},    // B4
    {440, 400},    // A4
    {392, 400},    // G4
    {349, 600},    // F4 (longer)
    {0, 0}         // End marker
};

// 7. Ascending Scale - Musical scale going up
const tone_step_t doorbell_ascending[] = {
    {262, 200},    // C4
    {294, 200},    // D4
    {330, 200},    // E4
    {349, 200},    // F4
    {392, 200},    // G4
    {440, 200},    // A4
    {494, 200},    // B4
    {523, 400},    // C5 (longer)
    {0, 0}         // End marker
};

// 8. Descending Scale - Musical scale going down
const tone_step_t doorbell_descending[] = {
    {523, 200},    // C5
    {494, 200},    // B4
    {440, 200},    // A4
    {392, 200},    // G4
    {349, 200},    // F4
    {330, 200},    // E4
    {294, 200},    // D4
    {262, 400},    // C4 (longer)
    {0, 0}         // End marker
};

// 9. Jingle - Cheerful melody
const tone_step_t doorbell_jingle[] = {
    {659, 200},    // E5
    {659, 200},    // E5
    {659, 400},    // E5 (longer)
    {659, 200},    // E5
    {659, 200},    // E5
    {659, 400},    // E5 (longer)
    {659, 200},    // E5
    {784, 200},    // G5
    {523, 200},    // C5
    {587, 200},    // D5
    {659, 600},    // E5 (long)
    {0, 0}         // End marker
};

// 10. Buzzer - Harsh buzzer sound
const tone_step_t doorbell_buzzer[] = {
    {200, 100},    // Low buzz
    {250, 100},    //
    {200, 100},    //
    {250, 100},    //
    {200, 100},    //
    {250, 300},    // Longer end
    {0, 0}         // End marker
};

// 11. Star Wars - Imperial March
const tone_step_t doorbell_star_wars[] = {
    {392, 500},    // G4
    {392, 500},    // G4
    {392, 500},    // G4
    {311, 350},    // Eb4
    {466, 150},    // Bb4
    {392, 500},    // G4
    {311, 350},    // Eb4
    {466, 150},    // Bb4
    {392, 1000},   // G4 (long)
    {0, 0}         // End marker
};

// 12. Bach - Toccata and Fugue in D minor opening
const tone_step_t doorbell_bach[] = {
    {440, 300},    // A4
    {392, 200},    // G4
    {440, 500},    // A4
    {349, 300},    // F4
    {330, 200},    // E4
    {294, 200},    // D4
    {277, 200},    // C#4
    {294, 800},    // D4 (long)
    {0, 0}         // End marker
};

// 13. Beatles - Let It Be opening
const tone_step_t doorbell_beatles[] = {
    {523, 400},    // C5
    {392, 400},    // G4
    {440, 400},    // A4
    {466, 400},    // Bb4
    {523, 400},    // C5
    {587, 400},    // D5
    {523, 400},    // C5
    {392, 800},    // G4 (long)
    {0, 0}         // End marker
};

// 14. Super Mario Bros theme
const tone_step_t doorbell_mario[] = {
    {659, 150},    // E5
    {659, 150},    // E5
    {0, 150},      // Rest
    {659, 150},    // E5
    {0, 150},      // Rest
    {523, 150},    // C5
    {659, 150},    // E5
    {0, 150},      // Rest
    {784, 300},    // G5
    {0, 0}         // End marker
};

// 15. Legend of Zelda secret sound
const tone_step_t doorbell_zelda[] = {
    {392, 200},    // G4
    {494, 200},    // B4
    {587, 200},    // D5
    {659, 200},    // E5
    {698, 200},    // F5
    {784, 200},    // G5
    {880, 200},    // A5
    {988, 400},    // B5 (longer)
    {0, 0}         // End marker
};

// 16. Tetris theme (Korobeiniki)
const tone_step_t doorbell_tetris[] = {
    {659, 200},    // E5
    {494, 100},    // B4
    {523, 100},    // C5
    {587, 200},    // D5
    {523, 100},    // C5
    {494, 100},    // B4
    {440, 200},    // A4
    {440, 100},    // A4
    {523, 100},    // C5
    {659, 200},    // E5
    {587, 100},    // D5
    {523, 100},    // C5
    {494, 400},    // B4 (long)
    {0, 0}         // End marker
};

// 17. Pink Panther theme
const tone_step_t doorbell_pink_panther[] = {
    {587, 200},    // D5
    {659, 200},    // E5
    {0, 200},      // Rest
    {698, 200},    // F5
    {784, 200},    // G5
    {0, 200},      // Rest
    {587, 200},    // D5
    {659, 200},    // E5
    {0, 200},      // Rest
    {698, 200},    // F5
    {784, 400},    // G5 (long)
    {0, 0}         // End marker
};

// 18. Mission Impossible theme
const tone_step_t doorbell_mission_impossible[] = {
    {587, 150},    // D5
    {587, 150},    // D5
    {0, 100},      // Rest
    {587, 150},    // D5
    {587, 150},    // D5
    {0, 100},      // Rest
    {587, 150},    // D5
    {587, 150},    // D5
    {0, 100},      // Rest
    {587, 150},    // D5
    {659, 300},    // E5 (longer)
    {0, 0}         // End marker
};

// 19. Harry Potter - Hedwig's Theme
const tone_step_t doorbell_harry_potter[] = {
    {494, 200},    // B4
    {659, 300},    // E5
    {784, 200},    // G5
    {740, 200},    // F#5
    {659, 400},    // E5
    {988, 300},    // B5
    {880, 600},    // A5 (long)
    {0, 0}         // End marker
};

// 20. Game of Thrones theme
const tone_step_t doorbell_game_of_thrones[] = {
    {392, 300},    // G4
    {523, 300},    // C5
    {587, 150},    // D5
    {659, 150},    // E5
    {698, 300},    // F5
    {523, 300},    // C5
    {587, 150},    // D5
    {659, 600},    // E5 (long)
    {0, 0}         // End marker
};

// 21. Nokia ringtone
const tone_step_t doorbell_nokia[] = {
    {659, 150},    // E5
    {587, 150},    // D5
    {370, 300},    // F#4
    {415, 300},    // G#4
    {554, 150},    // C#5
    {494, 150},    // B4
    {294, 300},    // D4
    {330, 300},    // E4
    {494, 150},    // B4
    {440, 150},    // A4
    {277, 300},    // C#4
    {330, 300},    // E4
    {440, 600},    // A4 (long)
    {0, 0}         // End marker
};

// 22. Happy Birthday
const tone_step_t doorbell_happy_birthday[] = {
    {523, 200},    // C5
    {523, 200},    // C5
    {587, 400},    // D5
    {523, 400},    // C5
    {698, 400},    // F5
    {659, 800},    // E5 (long)
    {0, 0}         // End marker
};

// 23. Beethoven - Für Elise
const tone_step_t doorbell_fur_elise[] = {
    {659, 200},    // E5
    {622, 200},    // D#5
    {659, 200},    // E5
    {622, 200},    // D#5
    {659, 200},    // E5
    {494, 200},    // B4
    {587, 200},    // D5
    {523, 200},    // C5
    {440, 600},    // A4 (long)
    {0, 0}         // End marker
};

// 24. Scott Joplin - The Entertainer
const tone_step_t doorbell_entertainer[] = {
    {587, 150},    // D5
    {622, 150},    // D#5
    {659, 150},    // E5
    {523, 300},    // C5
    {659, 150},    // E5
    {523, 300},    // C5
    {659, 150},    // E5
    {523, 600},    // C5 (long)
    {0, 0}         // End marker
};

// 25. A-ha - Take On Me
const tone_step_t doorbell_take_on_me[] = {
    {740, 200},    // F#5
    {740, 200},    // F#5
    {587, 200},    // D5
    {740, 200},    // F#5
    {0, 200},      // Rest
    {740, 200},    // F#5
    {659, 200},    // E5
    {0, 200},      // Rest
    {659, 200},    // E5
    {659, 200},    // E5
    {784, 400},    // G5 (long)
    {0, 0}         // End marker
};

// Array of all doorbell tones for easy access by index
const tone_step_t* doorbell_tones[] = {
    doorbell_ding_dong,
    doorbell_westminster,
    doorbell_simple_ding,
    doorbell_triple_chime,
    doorbell_alert,
    doorbell_tubular_bells,
    doorbell_ascending,
    doorbell_descending,
    doorbell_jingle,
    doorbell_buzzer,
    doorbell_star_wars,
    doorbell_bach,
    doorbell_beatles,
    doorbell_mario,
    doorbell_zelda,
    doorbell_tetris,
    doorbell_pink_panther,
    doorbell_mission_impossible,
    doorbell_harry_potter,
    doorbell_game_of_thrones,
    doorbell_nokia,
    doorbell_happy_birthday,
    doorbell_fur_elise,
    doorbell_entertainer,
    doorbell_take_on_me
};

// Doorbell names for display/debug
const char* doorbell_names[] = {
    "Ding-Dong",
    "Westminster",
    "Simple Ding",
    "Triple Chime",
    "Alert",
    "Tubular Bells",
    "Ascending Scale",
    "Descending Scale",
    "Jingle Bells",
    "Buzzer",
    "Star Wars",
    "Bach Toccata",
    "Beatles",
    "Super Mario",
    "Zelda Secret",
    "Tetris",
    "Pink Panther",
    "Mission Impossible",
    "Harry Potter",
    "Game of Thrones",
    "Nokia",
    "Happy Birthday",
    "Fur Elise",
    "The Entertainer",
    "Take On Me"
};

const int16_t sine_wave_table[] = {  
 0x7FFF,0x8323,0x8647,0x896A,0x8C8B,0x8FAA,0x92C7,0x95E1,0x98F8,0x9C0A,0x9F19,0xA223,0xA527,0xA826,0xAB1E,0xAE10
,0xB0FB,0xB3DE,0xB6B9,0xB98C,0xBC55,0xBF16,0xC1CD,0xC47A,0xC71C,0xC9B3,0xCC3F,0xCEBF,0xD132,0xD39A,0xD5F4,0xD842
,0xDA81,0xDCB3,0xDED6,0xE0EB,0xE2F1,0xE4E7,0xE6CE,0xE8A5,0xEA6C,0xEC23,0xEDC9,0xEF5E,0xF0E1,0xF254,0xF3B4,0xF503
,0xF640,0xF76B,0xF883,0xF989,0xFA7C,0xFB5C,0xFC28,0xFCE2,0xFD89,0xFE1C,0xFE9C,0xFF08,0xFF61,0xFFA6,0xFFD7,0xFFF5
,0xFFFE,0xFFF5,0xFFD7,0xFFA6,0xFF61,0xFF08,0xFE9C,0xFE1C,0xFD89,0xFCE2,0xFC29,0xFB5C,0xFA7C,0xF989,0xF883,0xF76B
,0xF640,0xF503,0xF3B4,0xF254,0xF0E1,0xEF5E,0xEDC9,0xEC23,0xEA6C,0xE8A5,0xE6CE,0xE4E7,0xE2F1,0xE0EB,0xDED6,0xDCB3
,0xDA81,0xD842,0xD5F4,0xD39A,0xD132,0xCEBF,0xCC3F,0xC9B3,0xC71C,0xC47A,0xC1CD,0xBF16,0xBC55,0xB98C,0xB6B9,0xB3DE
,0xB0FB,0xAE10,0xAB1E,0xA826,0xA527,0xA222,0x9F19,0x9C0A,0x98F8,0x95E1,0x92C7,0x8FAA,0x8C8B,0x8969,0x8647,0x8323
,0x7FFF,0x7CDB,0x79B7,0x7694,0x7373,0x7054,0x6D37,0x6A1D,0x6706,0x63F4,0x60E5,0x5DDB,0x5AD7,0x57D8,0x54E0,0x51EE
,0x4F03,0x4C20,0x4945,0x4672,0x43A8,0x40E8,0x3E31,0x3B84,0x38E2,0x364B,0x33BF,0x313F,0x2ECB,0x2C64,0x2A0A,0x27BC
,0x257D,0x234B,0x2128,0x1F13,0x1D0D,0x1B17,0x1930,0x1759,0x1592,0x13DB,0x1235,0x10A0,0x0F1D,0x0DAA,0x0C49,0x0AFB
,0x09BE,0x0893,0x077B,0x0675,0x0582,0x04A2,0x03D5,0x031C,0x0275,0x01E2,0x0162,0x00F6,0x009D,0x0058,0x0027,0x0009
,0x0000,0x0009,0x0027,0x0058,0x009D,0x00F6,0x0162,0x01E2,0x0275,0x031C,0x03D6,0x04A3,0x0583,0x0675,0x077B,0x0893
,0x09BE,0x0AFB,0x0C4A,0x0DAA,0x0F1D,0x10A1,0x1236,0x13DB,0x1592,0x1759,0x1930,0x1B17,0x1D0E,0x1F13,0x2128,0x234B
,0x257D,0x27BD,0x2A0A,0x2C64,0x2ECC,0x3140,0x33C0,0x364B,0x38E3,0x3B85,0x3E31,0x40E8,0x43A9,0x4673,0x4945,0x4C21
,0x4F04,0x51EE,0x54E0,0x57D9,0x5AD7,0x5DDC,0x60E5,0x63F4,0x6707,0x6A1D,0x6D37,0x7054,0x7374,0x7695,0x79B8,0x7CDB};

