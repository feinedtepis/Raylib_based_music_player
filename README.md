# Raylib Based Music Player

A small desktop music player built with C++ and [raylib](https://www.raylib.com/). The app presents a Spotify-inspired song browser over a scrolling cyberpunk city background, with searchable tracks, mouse-driven playback controls, and a custom scrollable list.

![Raylib Based Music Player screenshot](docs/screenshot.png)

## Features

- Search songs by title with live, case-insensitive filtering.
- Store and query the song catalog through an AVL binary search tree.
- Play tracks by clicking a song card.
- Pause or resume the current track.
- Skip to the next track.
- Scroll through the visible song list with the mouse wheel or scrollbar.
- Render layered parallax-style cyberpunk background textures.

## Project Structure

```text
.
├── anotherone.sln
├── anotherone/
│   ├── anotherone.vcxproj
│   ├── musical.cpp
│   ├── musical.c
│   └── resources/
│       ├── *.mp3
│       └── cyberpunk_street_*.png
└── docs/
    └── screenshot.png
```

The Visual Studio project currently builds `anotherone/musical.cpp`. The older `musical.c` and `anotherone.cpp` files are kept in the repository but are not the active compile target.

## Requirements

- Windows
- Visual Studio 2022 with the Desktop development with C++ workload
- raylib available to the Visual Studio project

## Build

1. Open `anotherone.sln` in Visual Studio.
2. Select `Debug|x64` or `Release|x64`.
3. Build the solution.
4. Run the generated executable from Visual Studio.

The app loads music and image files from `anotherone/resources`, so keep the executable's working directory aligned with the project layout or copy the `resources` folder beside the executable.

## Controls

- Click the search box and type to filter songs.
- Press Backspace to edit the search text.
- Click a song card to play it.
- Click Pause to pause or resume the active song.
- Click Skip to move to the next song.
- Use the mouse wheel or drag the scrollbar to browse the list.

## Included Tracks

The demo catalog is initialized in `musical.cpp` and includes tracks such as `20min`, `Bewafa`, `Blinding_Lights`, `Fein`, `Hangover`, `Kaho Na Kaho`, `Pretty_Little_Baby`, and `Winning_Speech`.
