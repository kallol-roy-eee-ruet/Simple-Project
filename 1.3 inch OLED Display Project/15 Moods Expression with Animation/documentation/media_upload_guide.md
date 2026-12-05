# Adding hardware photos, mood screenshots and demo video

This guide explains exactly where to place the visual evidence before publishing the repository.

## 1. Real hardware photographs

Place real photographs in `media/hardware/`.

Already included (supplied during the project conversation):

- `prototype-happy-face.jpg`
- `prototype-button-test.jpg`
- `prototype-system-online.jpg`

Add more actual prototype photos, for example:

- `prototype-top-view.jpg`
- `oled-wiring-closeup.jpg`
- `oled-back-pin-labels.jpg`
- `final-enclosure-front.jpg`

Use a clear, steady image and show the whole device. The README already displays `prototype-happy-face.jpg`.

## 2. One screenshot for each mood

Capture the real OLED while each mood is active. Put the 15 files in `media/moods/` using these exact names:

```text
01-happy.png
02-cheerful.png
03-excited.png
04-radiant.png
05-refreshed.png
06-enjoying.png
07-caring.png
08-smirk.png
09-love.png
10-playful.png
11-confident.png
12-curious.png
13-peaceful.png
14-sad.png
15-angry.png
```

Suggested capture method:

1. Enter the target mood using the button.
2. Wait for a clean frame (for animated moods, choose a representative frame).
3. Photograph the screen straight-on, avoiding glare, or take a display screenshot only if your capture setup genuinely records the OLED output.
4. Crop consistently to show the entire OLED active area. Do not redraw or fabricate pixels.
5. Save using the exact filename above.
6. Confirm that each new image appears in `media/moods/README.md`'s expected list; update the status from “To add” after adding it.

## 3. GIF or short demo video

Place demo media in `media/demo/`:

- `mood-bot-full-cycle.mp4` — recommended 15–30 second recording of all moods.
- `mood-bot-full-cycle.gif` — optional short loop for the README.
- `mood-bot-closeup.mp4` — optional close-up of key animations.

A useful demo should show the actual hardware, the button press, the mood transition and the animation. Keep the file reasonably sized. For large videos, link a YouTube demo or attach the file to a GitHub Release instead of committing a large binary to the source tree.

After adding `mood-bot-full-cycle.gif`, add this to the README under a **Demo** heading:

```markdown
![MOOD-BOT full mood cycle](media/demo/mood-bot-full-cycle.gif)
```

For an MP4, GitHub README playback may not be consistent across contexts; add a link instead:

```markdown
[Watch the MOOD-BOT full-cycle demo](media/demo/mood-bot-full-cycle.mp4)
```

## 4. Link individual mood images from the README

After all images exist, add a Mood Gallery section to the README with entries like:

```markdown
![HAPPY](media/moods/01-happy.png)
![LOVE](media/moods/09-love.png)
![SAD](media/moods/14-sad.png)
```

Do not add image links before the corresponding files exist, or GitHub will show broken image icons.

## 5. Final check

Before publishing, open each image and video from the GitHub repository page to confirm paths, spelling, and case match exactly. GitHub paths are case-sensitive.
