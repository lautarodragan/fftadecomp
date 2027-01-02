# The battle map

What the code in [`src/map/`](../src/map/) does. Types are in
[`include/map/`](../include/map/), mostly `map.h`. Every name has its evidence in
[`config/names/text.csv`](../config/names/text.csv). Scenes use the same maps.

## Cells

A map has 16 by 16 cells of two bytes, `gMapCells`: a height (0: there is no cell) and
flags. Use the functions, not the array:

| Function | Gives |
| --- | --- |
| `IsMapCell(column, row)` | Is there a cell? Ask this first |
| `GetCellHeight` | The height |
| `GetCellSurfaceHeight` | Where a unit stands: one lower in water |
| `GetCellFlags`, `SetCellFlags` | `enum MapCellFlag` |

| Flag | Meaning |
| --- | --- |
| 1 | Only units that fly or jump anywhere may cross it; nobody stops there |
| 2 | Water. Everyone may cross it, but only units that can stand in it, or on it, may stop |
| 4 | Everyone may cross it, almost nobody may stop. Only maps 131 and 152 to 155 have it |
| 8 | Nobody may enter, for example a tree |

Walking itself is not here: `func_08097814` gives each cell to the path search, and
`func_0812E3E8` says where a unit may stop.

## Coordinates

| | Unit | Functions |
| --- | --- | --- |
| Cell | column, row, height | `WorldToCell` |
| World: x, y, z | 32 for a cell, 16 for a step of height. **y is the height**, z the row | `CellToWorld` (centre of the cell) |
| Map | Pixels of the picture | `WorldToMap` |
| Screen | Map minus camera | `WorldToScreen` |

```text
map_x = x / 2 - z / 2        + gMapView.scene_x
map_y = x / 4 + z / 4 - y / 2 + gMapView.scene_y
depth = x + z                  larger: more in front
```

So one column is 16 pixels right and 8 down, one row 16 left and 8 down, one height 8 up.

## Camera

`gMapView.camera_x` and `camera_y` are the pixel of the map in the top left corner of the
screen. `GetCamera` reads it, `SetCamera` jumps. The others start a movement that
`UpdateMap` carries out, and return its frames (`IsCameraMoving` tells when it ends):

- `MoveCamera`: at the speed of `SetCameraSpeed`;
- `MoveCameraAtSpeed`, `MoveCameraInFrames`: as they say;
- `MoveCameraEased`: slow at both ends. It takes a highest speed and ignores it.

`StartMapShake(axes, pixels, interval, jitter)` shakes the map, `StopMapShake` ends it.

The tilemap of the screen holds only a part of the map. When the camera leaves it,
`UpdateMapScroll` asks for the next part to be drawn.

## Marked cells

The blue cells of Move and the green ones of Action are the range overlay. While it is
open the map is on backgrounds 2 and 3, and the marks are on 0 and 1.

`func_08022BA4` opens it with the tiles that the battle uses. After three frames
`IsRangeOverlayReady` is true, and then:

- `MarkRangeCell(column, row, kind)`: 1 is the colour of Move, 2 that of Action, 0
  removes the mark;
- `GetRangeCell` reads it back; `ClearRangeOverlay` removes all; `CloseRangeOverlay`.

Cells of one kind and height get no border between them.

These are only marks. Where the unit may really go is decided by the path search.

## Loading a map

`SelectMap(number, variant)` chooses one of 162 maps, counted **from 1** (0: none), and
`UpdateMap`, a task, loads it over several frames. `gMapGrid.map` counts from 0.

A map is a row of `gMapResources`: tiles, tilemap, front cells, palette, terrain (the
cells), up to five tile animations, and a backdrop. Tilemap, front cells and terrain may
be *changes to another map*: a map of the same place in another state stores only what is
different. [`tools/extract_map_table.py`](../tools/extract_map_table.py),
`extract_map_layout.py` and `extract_map_graphics.py` read them; `map_runs.h` has the
formats.

`StartMapChangeAtCamera` changes a map while it is shown, step by step: each step fades in,
and then replaces tiles, front cells and terrain.

There are three palettes for each map. The colour mode in the options
(`gGame.settings.color_mode`) chooses: 0 takes the one of the map, 1 and 2 those of two
other tables. A mod that changes the colours of a map has to change all three.

## What is in front

The map has two layers, and sprites go behind the front one. For every 16 by 8 pixels,
the *front cells* say which cell is seen there. A part of a sprite gets a lower priority
when one of these cells is nearer than the cell of the sprite: `GetMapPriorityAt`.

## The sky

The colour behind the map is a colour for each line of the screen, `gBackdropColors`,
copied by DMA at every HBlank. With more than 160 colours the sky scrolls with the height
of the camera. `ChangeBackdrop(number)` takes another one.

## Where to change what

| To change | Look at |
| --- | --- |
| Height or flags of a cell, in one map | The end of `LoadMapCells`: `gMapGrid.map` says which map it is, `GetMapCell` gives the cell |
| Who may walk where | `func_08097814`, `func_0812E3E8` |
| Speed of the camera | `SetCameraSpeed` and its callers |
| Shaking | `StartMapShake`, `UpdateMapShake` |
| Colours of the marks | `func_08022BA4` |
| Show more or other marks | `MarkRangeCell` |

The picture does not follow the heights: a cell that is made higher looks as before, but
units and marks are drawn higher on it.

Heights, flags 1, 2, 4 and 8, camera, shaking and both colours of the marks were
checked in an emulator by writing to the memory during a battle.
