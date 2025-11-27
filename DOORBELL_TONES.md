# Pico W Doorbell - Tone Reference Guide

This document describes all 25 available doorbell tones, their musical characteristics, and how to trigger them.

## Quick Reference

| ID | Name | Description | Style |
|----|------|-------------|-------|
| 0 | Ding-Dong | Classic two-tone chime (E5→C5) | Traditional |
| 1 | Westminster | Big Ben 8-note chime | Traditional |
| 2 | Simple Ding | Single high note (A5) | Minimalist |
| 3 | Triple Chime | Three ascending notes (C5→E5→G5) | Traditional |
| 4 | Alert | Quick alternating high-low (A5/F5) | Attention |
| 5 | Tubular Bells | Mike Oldfield inspired melody | Musical |
| 6 | Ascending Scale | Musical scale C4→C5 | Musical |
| 7 | Descending Scale | Musical scale C5→C4 | Musical |
| 8 | Jingle Bells | Christmas classic melody | Seasonal |
| 9 | Buzzer | Harsh buzzer sound | Industrial |
| 10 | Star Wars | Imperial March opening | Pop Culture |
| 11 | Bach Toccata | Toccata and Fugue in D minor | Classical |
| 12 | Beatles | Let It Be opening | Pop/Rock |
| 13 | Super Mario | Super Mario Bros theme | Video Game |
| 14 | Zelda Secret | Legend of Zelda secret sound | Video Game |
| 15 | Tetris | Korobeiniki (Tetris theme) | Video Game |
| 16 | Pink Panther | Pink Panther theme | Movie/TV |
| 17 | Mission Impossible | Mission Impossible theme | Movie/TV |
| 18 | Harry Potter | Hedwig's Theme | Movie/TV |
| 19 | Game of Thrones | Game of Thrones main theme | Movie/TV |
| 20 | Nokia | Classic Nokia ringtone | Retro Tech |
| 21 | Happy Birthday | Happy Birthday song | Celebration |
| 22 | Für Elise | Beethoven's Für Elise | Classical |
| 23 | The Entertainer | Scott Joplin ragtime | Classical |
| 24 | Take On Me | A-ha's Take On Me | Pop/Rock |

## API Usage

### HTTP Endpoint
```
GET http://<pico-ip>/doorbell?type=<0-24>
```

**Examples:**
```bash
# Trigger classic ding-dong
curl http://192.168.50.212/doorbell?type=0

# Trigger Star Wars theme
curl http://192.168.50.212/doorbell?type=10

# Trigger Super Mario
curl http://192.168.50.212/doorbell?type=13
```

### Web Interface
Access the web interface at `http://<pico-ip>/` to see all available tones with clickable buttons.

## Detailed Tone Descriptions

### Traditional Doorbells (0-4)

**0. Ding-Dong**
- Classic two-tone doorbell chime
- Notes: E5 (659 Hz) → C5 (523 Hz)
- Duration: ~1 second
- Use case: Standard residential doorbell

**1. Westminster**
- Famous Big Ben chime pattern
- 8-note melody in E-C-D-G pattern
- Duration: ~3 seconds
- Use case: Elegant, formal entrance

**2. Simple Ding**
- Single sustained high note
- Note: A5 (880 Hz)
- Duration: ~0.5 seconds
- Use case: Minimalist, modern aesthetic

**3. Triple Chime**
- Three ascending notes
- Notes: C5 → E5 → G5 (major triad)
- Duration: ~1.5 seconds
- Use case: Pleasant, welcoming tone

**4. Alert**
- Quick alternating high-low pattern
- Notes: A5 ↔ F5 (rapid alternation)
- Duration: ~1.2 seconds
- Use case: Urgent notification

### Musical Scales & Melodies (5-9)

**5. Tubular Bells**
- Inspired by Mike Oldfield's "Tubular Bells"
- Descending scale: E5 → D5 → C5 → B4 → A4 → G4 → F4
- Duration: ~3 seconds
- Use case: Distinctive, memorable

**6. Ascending Scale**
- Complete octave ascending
- Notes: C4 → D4 → E4 → F4 → G4 → A4 → B4 → C5
- Duration: ~2 seconds
- Use case: Uplifting, positive

**7. Descending Scale**
- Complete octave descending
- Notes: C5 → B4 → A4 → G4 → F4 → E4 → D4 → C4
- Duration: ~2 seconds
- Use case: Calming, settling

**8. Jingle Bells**
- Opening of "Jingle Bells" Christmas carol
- Classic holiday melody
- Duration: ~2.5 seconds
- Use case: Seasonal/holiday decoration

**9. Buzzer**
- Harsh industrial buzzer sound
- Low frequency alternation (200-250 Hz)
- Duration: ~0.8 seconds
- Use case: Attention-grabbing, industrial

### Pop Culture - Movies & TV (10, 16-19)

**10. Star Wars**
- Imperial March opening theme
- Iconic Darth Vader theme by John Williams
- Duration: ~4 seconds
- Use case: Sci-fi fans, dramatic entrance

**16. Pink Panther**
- Henry Mancini's Pink Panther theme
- Jazzy, playful melody
- Duration: ~2.5 seconds
- Use case: Playful, mysterious

**17. Mission Impossible**
- Lalo Schifrin's Mission Impossible theme
- Rapid, suspenseful rhythm
- Duration: ~1.5 seconds
- Use case: Dramatic, urgent

**18. Harry Potter**
- Hedwig's Theme by John Williams
- Magical, whimsical melody
- Duration: ~2.5 seconds
- Use case: Fantasy fans, magical atmosphere

**19. Game of Thrones**
- Main theme by Ramin Djawadi
- Epic, medieval-inspired
- Duration: ~2.5 seconds
- Use case: Fantasy/medieval theme

### Classical Music (11, 22-23)

**11. Bach Toccata**
- Toccata and Fugue in D minor by J.S. Bach
- Famous organ piece opening
- Duration: ~3 seconds
- Use case: Dramatic, gothic atmosphere

**22. Für Elise**
- Beethoven's "Für Elise" opening
- One of the most recognizable classical pieces
- Duration: ~2 seconds
- Use case: Elegant, refined

**23. The Entertainer**
- Scott Joplin's ragtime classic
- Upbeat, cheerful melody
- Duration: ~2 seconds
- Use case: Vintage, playful atmosphere

### Pop & Rock (12, 24)

**12. Beatles**
- "Let It Be" opening melody
- Paul McCartney's iconic ballad
- Duration: ~3 seconds
- Use case: Classic rock fans, nostalgic

**24. Take On Me**
- A-ha's synth-pop classic
- Distinctive 80s melody
- Duration: ~2.5 seconds
- Use case: 80s nostalgia, upbeat

### Video Games (13-15)

**13. Super Mario**
- Super Mario Bros main theme
- Iconic Nintendo melody by Koji Kondo
- Duration: ~1.5 seconds
- Use case: Gamers, playful atmosphere

**14. Zelda Secret**
- Legend of Zelda secret discovery sound
- Ascending triumphant fanfare
- Duration: ~1.8 seconds
- Use case: Achievement notification, gamers

**15. Tetris**
- Korobeiniki (Russian folk song)
- Famous Tetris theme
- Duration: ~3 seconds
- Use case: Retro gaming fans

### Retro & Celebration (20-21)

**20. Nokia**
- Classic Nokia ringtone
- "Grande Valse" by Francisco Tárrega
- Duration: ~3.5 seconds
- Use case: Nostalgia, retro tech

**21. Happy Birthday**
- Traditional "Happy Birthday" song opening
- Universal celebration melody
- Duration: ~2.5 seconds
- Use case: Birthday notifications, celebrations

## Technical Details

### Audio Specifications
- **Sample Rate:** 40 kHz
- **Channels:** 2 (stereo)
- **Bit Depth:** 32-bit (internal processing)
- **Synthesis:** Pure sine wave generation
- **Hardware:** I2S DAC (PCM5101A or CS4344)

### Tone Structure
Each tone is defined as an array of `tone_step_t` structures:
```c
typedef struct {
    uint16_t frequency;    // Frequency in Hz (0 = rest/silence)
    uint16_t duration_ms;  // Duration in milliseconds
} tone_step_t;
```

### Musical Note Frequencies (Reference)
| Note | Frequency (Hz) | Note | Frequency (Hz) |
|------|----------------|------|----------------|
| C4   | 262            | C5   | 523            |
| C#4  | 277            | C#5  | 554            |
| D4   | 294            | D5   | 587            |
| D#4  | 311            | D#5  | 622            |
| E4   | 330            | E5   | 659            |
| F4   | 349            | F5   | 698            |
| F#4  | 370            | F#5  | 740            |
| G4   | 392            | G5   | 784            |
| G#4  | 415            | A5   | 880            |
| A4   | 440            | B5   | 988            |
| B4   | 494            | C6   | 1047           |

## Customization

### Adding New Tones
1. Define tone sequence in `lib/audio_data/audio_data.c`
2. Add enum entry to `doorbell_type_t` in `lib/audio_data/audio_data.h`
3. Add extern declaration in header
4. Add to `doorbell_tones[]` array
5. Add name to `doorbell_names[]` array
6. Rebuild firmware

### Example Custom Tone
```c
// Custom doorbell - Simple beep pattern
const tone_step_t doorbell_custom[] = {
    {1000, 200},   // 1 kHz for 200ms
    {0, 100},      // Silence for 100ms
    {1000, 200},   // 1 kHz for 200ms
    {0, 0}         // End marker (required)
};
```

## Hardware Configuration

### Waveshare Pico Audio Board
- **Rev1 (PCM5101A):**
  - DIN: GPIO 26
  - BCK: GPIO 27
  - LRCK: GPIO 28

- **Rev2.1 (CS4344):**
  - DIN: GPIO 22
  - MCLK: GPIO 26
  - LRCK: GPIO 27
  - SCLK: GPIO 28

### WiFi Configuration
Edit `wifi_config.h`:
```c
#define WIFI_SSID "YourNetworkName"
#define WIFI_PASSWORD "YourPassword"
```

## Troubleshooting

**No sound output:**
- Check audio board revision matches code configuration
- Verify speaker/headphones connected
- Check volume on amplifier (if using external amp)

**Web interface not loading:**
- Verify Pico W connected to WiFi (check serial output)
- Confirm IP address via serial terminal
- Try regenerating fsdata.c: `./makefsdata.sh`

**Tone sounds wrong:**
- Verify sample rate matches hardware (40 kHz default)
- Check for correct audio board pin configuration
- Ensure firmware fully flashed (check .uf2 file size)

## Credits

- **Hardware:** Waveshare Pico Audio Board
- **Microcontroller:** Raspberry Pi Pico W (RP2040)
- **SDK:** Raspberry Pi Pico SDK
- **Network Stack:** lwIP (Lightweight TCP/IP)
- **Musical Themes:** Various composers and artists (see individual tone descriptions)

## License

This project is provided as-is for educational and personal use.
Musical themes are property of their respective copyright holders.

---

**Last Updated:** 2025-11-27
**Firmware Version:** 1.0
**Total Tones:** 25

