# Launcher themes

Themes use JSON instead of CSS because this launcher is rendered directly with SDL2, not a browser.

Each theme file should have this shape:

```json
{
  "name": "My Theme",
  "background": [16, 16, 22],
  "tile": [48, 52, 68],
  "accent": [105, 145, 255]
}
```

The color values are RGB numbers from 0 to 255. At runtime, the launcher reads themes from the user configuration directory's `themes/` subfolder (next to `apps.json` and `settings.json`). The three files here are starter examples. Copy or edit them in that runtime folder to add a theme. Invalid JSON files are skipped. The in-app **+ Add theme** row is intentionally a placeholder for now.
