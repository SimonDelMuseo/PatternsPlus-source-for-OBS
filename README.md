An OBS source that generates static or animated patterns via a GPU shader, designed to be used as backgrounds or overlays.
---

## GENERAL INFORMATION
IMPORTANT: DOUBLE-CLICKING A PROPERTY'S SLIDER HANDLE RETURNS IT TO ITS DEFAULT VALUE.

### PRESET SYSTEM
- "Preset" dropdown: "None" + 6 factory presets (Starry Sky, Maze, Rain, Disco Lights, Snow, Honeycomb) + the presets you save as a user.
- Buttons: "Export preset", "Import preset", "Delete preset".
    - Presets are JSON files: they are exported and imported from any folder.
    - "Delete preset" only appears with a user preset selected; factory presets cannot be deleted or overwritten.

### BACKGROUND
- "Paint background": Own color and opacity. When off, the background is transparent.

### SHAPES
- 10 shape types:
    - Circle.
    - Square.
    - Diamond.
    - Plus.
    - Polygon (3 to 12 sides).
    - Star.
    - Horizontal line.
    - Vertical line.
    - Custom image: Image file (png · jpg · jpeg · bmp · gif · tga).
    - OBS source.
- You can add up to 8 shapes to the pattern using the "+ Add shape" / "- Remove shape" buttons.

### GEOMETRY
- Size.
- Rotation
- Polygon sides (visible only with polygons).

### STYLE
- Fill: Color, opacity and edge smoothness.
- Fill gradient: 3 gradient types (linear, radial and diamond) with color inversion and direction in degrees.
- Grain: Opacity and particle size (noise over the fill).
- Fill texture: Image or OBS source overlaid on the fill of any shape.
- Outline: Color, gradient (same options), opacity and thickness.
- Glow (neon): Intensity and color.
- Shadow: Opacity, light angle, distance, color and blur (linear, dual, radial, gaussian + amount).

### MOVEMENT
- Auto-rotation in degrees per second (positive or negative).
- Displacement within the cell: none, orbital, wave, random, fall, with amount and frequency.
- Pulse: Intensity and speed.

### VARIATION
- Visibility: none, static and animated (% of hidden shapes and speed).
- Twinkle: Intensity and speed.
- Size, rotation and hue variation.

### MIXER (Mixes the shapes within the pattern)
- Mix: Randomly assigns each cell to the shapes (visible only with 2 or more shapes).
- Mix opacity: Master opacity for the entire output.
- Vignette: Radial transparency that attenuates only the shapes toward the corners.
- GENERAL:
    - Grid: Square, staggered, hexagonal, diamond, polar and random.
    - Density (number of cells).
    - Mirror symmetry: no mirror, left-right, top-bottom and both, with No. of reflections (1 to 16; with "Both" = N×N copies).
- MOVEMENT (global):
    - Displacement: Speed, angle and type (linear, triangle, bounce, ease in/out, orbit and random) with frequency.
    - Drift: Intensity and speed (smooth, continuous sway of the pattern).
    - Move with audio: choose an audio source and the intensity.
    - Layer 2 (parallax): a second layer of the pattern at a different scale, speed and opacity.
- "Mixer by default" button to reset all Mixer properties.

### PERFORMANCE AND MISCELLANEOUS:
- Flicker-free continuous scrolling: the pattern wraps per cell, so mixes, variations, visibility, twinkle and hue are not re-randomized on the jumps.
- Interface translated into 9 languages: German · English · Spanish · French · Italian · Japanese · Korean · Russian · Simplified Chinese.
- Developer signature with links to the releases and the website.

![Preset Maze](images-readme/laberinto.png)

![Preset Disco Lights](images-readme/disco%20retro.png)

![Preset Snow](images-readme/nieve.png)

![Preset Honeycomb](images-readme/panal.png)
---

## 📜 PERSONAL NOTE
This plugin is and will always be FREE. It's my way of thanking the community for all the contributions from which I've learned so much in my projects.
