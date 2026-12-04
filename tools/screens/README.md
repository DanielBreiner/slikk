# Screen library

Every screen of the UI and its states, numbered (section.screen.state), as one page.

```
python3 tools/screens/library.py              # render and build build/screens/site/
python3 tools/screens/library.py --no-render  # rebuild the page from the last renders
```

- Renders come from `tests/ui_render.c` with `SCREENS_DIR` set: every scene, every page (each engine's own
  EDIT pages), each page with SHIFT held, HOME per engine, in SKIFF and HI-CON. PPMs: `build/screens/ppm/`.
- `numbers.tsv` keeps the numbers stable: a screen keeps its number, a new one takes the next free number of its
  section. Commit it when it changes.
- To compare before and after a change: build once, copy `build/screens/ppm/`, change, build again, diff the PPMs.
- The page is published as the artifact "Skiff screen library"; republish `build/screens/site/` after a rebuild.
