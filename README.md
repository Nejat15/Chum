# Chum

A gothic body horror cooking game that runs in the browser. You are the chef on a cruise ship for seven nights. Cook what comes up. Feed your dishwasher. Don't look too long at the catch.

**Play it:** https://nejat15.github.io/Chum/

About forty-five minutes, on a computer or a phone. Best with sound. The game has body horror, wounds, disturbing faces and brief flashes. The flashes are off if your device is set to reduce motion.

## Controls

| Input | What it does |
| --- | --- |
| Drag | clean the catch, turn a dial, lift a mask |
| Click, tap | choose, cut, pound; hold to salt and sear |
| 1 to 9 | pick a reply |
| Space, Enter | the same: hold to clean, salt and sear, press to cut and pound |

"Relaxed timing" on the title screen slows the cutting and cooking. The game saves at the start of each night and again after dinner, in your own browser. You can't see everything in one voyage.

## What is in here

- `index.html` the whole game: script, story, sound and interface. No build step
- `img/` the engravings
- `font/` IM Fell English and IM Fell Double Pica SC, under the SIL Open Font License
- `tools/art/` the program that made the engravings: `r.c` sculpts each scene and scratches it into ink, `build.py` lists every picture
- `tools/test/` scripts that play whole runs (spoilers)

To run it yourself: `python3 -m http.server`, then open http://localhost:8000.

To redraw the pictures (Linux, needs gcc, Python and Pillow):

```
cd tools/art
gcc -Ofast -march=native -fopenmp r.c -o r -lm
python3 build.py          # all of them, or name some: python3 build.py title burn
```

Every push to `main` puts the game online through GitHub Pages (`.github/workflows/pages.yml`).

## Credits

Inspired by *The King in Yellow* (1895) by Robert W. Chambers. Lettering from the Fell Types, digitised by Igino Marini.
