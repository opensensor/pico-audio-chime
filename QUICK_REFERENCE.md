# Pico W Doorbell - Quick Reference Card

## 🔔 All 25 Doorbell Tones

### Traditional (0-4)
```
0  - Ding-Dong          Classic E5→C5 chime
1  - Westminster        Big Ben 8-note chime
2  - Simple Ding        Single A5 note
3  - Triple Chime       C5→E5→G5 ascending
4  - Alert              A5/F5 alternating
```

### Musical (5-9)
```
5  - Tubular Bells      Mike Oldfield melody
6  - Ascending Scale    C4 to C5 scale
7  - Descending Scale   C5 to C4 scale
8  - Jingle Bells       Christmas melody
9  - Buzzer             Industrial buzzer
```

### Movies & TV (10, 16-19)
```
10 - Star Wars          Imperial March
16 - Pink Panther       Henry Mancini theme
17 - Mission Impossible Lalo Schifrin theme
18 - Harry Potter       Hedwig's Theme
19 - Game of Thrones    Main theme
```

### Classical (11, 22-23)
```
11 - Bach Toccata       Toccata & Fugue in D minor
22 - Für Elise          Beethoven classic
23 - The Entertainer    Scott Joplin ragtime
```

### Pop & Rock (12, 24)
```
12 - Beatles            Let It Be
24 - Take On Me         A-ha synth-pop
```

### Video Games (13-15)
```
13 - Super Mario        Mario Bros theme
14 - Zelda Secret       Secret discovery sound
15 - Tetris             Korobeiniki theme
```

### Retro & Celebration (20-21)
```
20 - Nokia              Classic ringtone
21 - Happy Birthday     Birthday song
```

## 🌐 HTTP API

**Trigger any tone:**
```bash
curl http://<pico-ip>/doorbell?type=<0-24>
```

**Examples:**
```bash
# Classic doorbell
curl http://192.168.50.212/doorbell?type=0

# Star Wars
curl http://192.168.50.212/doorbell?type=10

# Super Mario
curl http://192.168.50.212/doorbell?type=13

# Happy Birthday
curl http://192.168.50.212/doorbell?type=21
```

## 🎵 Categories by Use Case

**Formal/Professional:**
- 1 (Westminster), 11 (Bach), 22 (Für Elise)

**Fun/Playful:**
- 13 (Mario), 14 (Zelda), 16 (Pink Panther), 23 (Entertainer)

**Dramatic/Epic:**
- 10 (Star Wars), 17 (Mission Impossible), 19 (Game of Thrones)

**Minimalist:**
- 2 (Simple Ding), 6 (Ascending), 7 (Descending)

**Nostalgic:**
- 12 (Beatles), 15 (Tetris), 20 (Nokia), 24 (Take On Me)

**Seasonal:**
- 8 (Jingle Bells), 21 (Happy Birthday)

**Attention-Grabbing:**
- 4 (Alert), 9 (Buzzer), 17 (Mission Impossible)

## 🔧 Quick Setup

1. **Flash firmware:** Copy `audio_firmware.uf2` to Pico W in BOOTSEL mode
2. **Configure WiFi:** Edit `wifi_config.h` with your SSID/password
3. **Find IP:** Check serial output (115200 baud) or router DHCP table
4. **Access:** Open `http://<pico-ip>/` in browser

## 📊 Tone Duration Guide

| Duration | Tones |
|----------|-------|
| < 1s     | 2, 4, 9, 13 |
| 1-2s     | 0, 3, 6, 7, 14, 17, 22, 23 |
| 2-3s     | 1, 5, 8, 12, 15, 16, 18, 19, 21, 24 |
| 3-4s     | 10, 11, 20 |

## 🎹 Musical Key Reference

**C Major:** 0, 3, 6, 7, 12, 21  
**D Minor:** 11, 19  
**E Major:** 1, 5  
**F# Major:** 24  
**Various:** 8, 10, 13, 14, 15, 16, 17, 18, 20, 22, 23

## 💡 Pro Tips

- **Test mode:** Comment out `#define WIFI_SERVER_MODE` in `main.c` to cycle through all tones
- **Volume:** Adjust in `main.c` - `Volume_32(samples, 256, 60)` - change `60` (0-100)
- **Custom tones:** Add to `audio_data.c` following existing pattern
- **Web refresh:** Run `./makefsdata.sh` after editing HTML files

## 🐛 Common Issues

**404 Error:** Regenerate fsdata.c with `./makefsdata.sh` and rebuild  
**No WiFi:** Check SSID/password in `wifi_config.h`  
**No Sound:** Verify audio board revision matches pin config  
**Wrong Tone:** Check `DOORBELL_COUNT` matches array sizes

---

**See DOORBELL_TONES.md for detailed documentation**

