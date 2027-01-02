<div align="center">

<img src="docs/icon.png" alt="" width="112">

# Blood-Orquestator

**All your consoles in one window.**

[![License: MIT](https://img.shields.io/badge/License-MIT-dc1f3a?style=flat-square&labelColor=0a0a0a)](LICENSE)
[![Windows 10 | 11](https://img.shields.io/badge/Windows-10%20%7C%2011-dc1f3a?style=flat-square&labelColor=0a0a0a)](#requirements)
[![Blood 0.0.28](https://img.shields.io/badge/Blood-0.0.28-dc1f3a?style=flat-square&labelColor=0a0a0a)](https://blood-lang.org)

[Download](../../releases/latest) · [Features](#features) · [Guide](#guide) · [Build](#build-from-source)

English · [Español](README.es.md)

<img src="docs/demo.gif" alt="Four panes: typing in consoles, dragging dividers and moving a console to another place" width="944">

</div>

Blood-Orquestator puts all your `cmd` and PowerShell consoles side by side in a mosaic, each in its own
folder, with your Markdown notes next to them. It is made for working with terminal agents such as Claude Code while
you keep using your other consoles. It is written in [Blood](https://blood-lang.org).

> [!WARNING]
> This is an early version. Blood is pre-alpha and its Windows support is experimental.

## Features

- **A mosaic that arranges itself.** Consoles form rows and columns as you open them. Drag dividers and
  headers to have it your way: aligned dividers move together, and `Shift` moves just one piece.
- **Real consoles.** Each pane is `cmd`, Windows PowerShell or PowerShell 7 on ConPTY, with colours,
  full-screen programs, mouse, history, search and links.
- **Consoles that come and go.** Drag one out to give it its own window, and drag it back to dock it.
  Its program is never interrupted.
- **Folders and names.** Save the folders you use, name each console after its project, and group them
  in tabs.
- **Markdown viewer and editor**, with images, live preview and a minimap of the whole document. It follows
  the file when another program changes it, and never overwrites what you haven't saved.
- **Nothing stops.** Consoles go on while you move or resize the window.
- **Liquid ASCII blood** flows behind the text, ported from the simulation on blood-lang.org. It follows
  the mouse, splashes when you click, and can be turned off.
- **English and Spanish.**

<table>
<tr>
<td><img src="docs/mosaic.png" alt="Nine consoles in a mosaic with custom sizes"></td>
<td><img src="docs/document.png" alt="Two consoles next to a Markdown document"></td>
</tr>
</table>

## Install

Download the archive from [Releases](../../releases/latest), extract it and run
`blood-orquestator.exe`. There is nothing to install.

### Requirements

- 64-bit Windows 10 or 11 with Direct3D 12
- A processor with AVX2, like most since 2013
- [Microsoft Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe), which many
  programs already install

The program isn't signed, so SmartScreen may warn you the first time. Each release has a SHA-256 to
check the download.

## Guide

```sh
blood-orquestator.exe                              # starts empty
blood-orquestator.exe C:\project C:\other notes.md  # opens each one in a pane
bo                                                 # a console here, in the window already open
```

| Action | How |
|---|---|
| Open a console | **+ console**, then type the path or press *browse*. A double click on the path selects all of it |
| Open a console from another terminal | Type `bo` in any folder, in a terminal or in the Explorer address bar, and it opens in the window that is already open, or in a new one. `bo C:\project notes.md` opens those instead. Press *add to PATH* in the settings once |
| Open a saved folder | Click its name; `↗` opens it in another tab |
| Change sizes | Drag a divider: aligned ones move together. At a crossing you move both axes. With `Shift` you move only the piece you touch |
| Even out sizes | Double-click the divider |
| Move a pane | Drag its header. Near a side it splits that pane; in the middle they swap; at the rim of the window it takes the whole row or column |
| Go back to the mosaic | `▦` |
| Name a console | Double-click its header, or `✎`. If its folder is saved, the list changes too |
| Take a console out | Drag its header out of the pane area, for example towards the tabs, or press `⇱` |
| Bring it back | Drag its window over the main one, or press `⇲`. With `Ctrl` it stays loose |
| Edit a Markdown file | `✎` in its header or `Ctrl+E`; the same again goes back to the preview. `●` means there are unsaved changes, and **save** or `Ctrl+S` saves them |
| Open a Markdown file | Drop it on the window from the Explorer, press **+ md**, or click it in the sidebar. A dropped folder opens a console in it |
| Move around a document | Click or drag the minimap, or use the wheel |
| Copy and paste | `Ctrl+C` with text selected and `Ctrl+V`, or right-click. `Ctrl+A` selects everything in the console |
| Keep a to-do list | The **tasks** tab, always the first one. Click a task to finish it, mark it *urgent* to put it on top. Create projects to group them, and click a project to add tasks to it. Consoles go on behind it |
| Open a console as administrator | **+ console**, type the path and press *as administrator*. It opens in another window, marked `ADMIN` |

<details>
<summary><b>Keyboard shortcuts</b></summary>

| Shortcut | Action |
|---|---|
| `Ctrl+Shift+N` / `Ctrl+Shift+E` | Another console in the same folder, in the mosaic / below this one |
| `Ctrl+Shift+G` | Arrange as a mosaic |
| `Ctrl+Shift+R` | Change the name |
| `Ctrl+Shift+O` | Open a console in another path |
| `Ctrl+Shift+S` | Save the folder |
| `Ctrl+Shift+M` | Open a Markdown file |
| `Ctrl+E` | Edit the document, or go back to the preview |
| `Ctrl+S`, `Ctrl+Z`, `Ctrl+Y` | Save, undo and redo in the editor |
| `Ctrl+Shift+W` | Close the pane |
| `Ctrl+Shift+←` / `Ctrl+Shift+→` | Previous / next pane |
| `Ctrl+Shift+T`, `Ctrl+Tab` | New tab, switch tabs |
| `Ctrl+A` | Select all the text of the console or the document |
| `Ctrl+Shift+K` | Show or hide the tasks |
| `Ctrl+Shift+F` | Search in the console |
| `Ctrl+Shift+B` / `Ctrl+Shift+L` | Show or hide the blood / the sidebar |
| `Ctrl+,` | Settings |
| `Ctrl++`, `Ctrl+-`, `Ctrl+0` | Text size |

</details>

### Your changes are safe

Closing a document, its tab or the window with unsaved changes asks for confirmation. If another
program, such as an agent, changes the file while you have unsaved changes, your text stays as it is
and saving warns you before overwriting the other version. Without unsaved changes, the editor just
follows the file, and `Ctrl+Z` brings back the previous text. Files keep their line breaks.

### Settings

The gear at the bottom of the sidebar, or `Ctrl+,`:

| Setting | What it does |
|---|---|
| Language | English or Spanish |
| New consoles use | `cmd`, PowerShell or PowerShell 7: the ones on your computer. You can also choose when you open a console, and a saved folder remembers its own |
| Blood animation | Turns the background on or off |
| Animation without focus | Frames per second of the blood while you use another window, from 0 (paused) to 24. 8 by default |
| Keep running while moving | The app moves its windows itself, because Windows pauses a program while its window is dragged. Dropping a window on an edge of the screen still snaps it: the top maximizes, the sides take half and the corners a quarter. Turn it off to get back Windows' own snapping, with its preview and layouts |
| Window opacity | From 70% to 100%. 98% by default. Only backgrounds become translucent |
| Administrator | Opens another window as administrator, and so are all its consoles. This one stays as it is |
| `bo` command | Writes `bo.cmd` in `%LOCALAPPDATA%\Blood-Orquestator\bin` adds that folder to your user PATH and registers it for the Explorer address bar. Terminals opened afterwards know it. If you move the program, press it again |
| Look for updates | Asks GitHub for a new version when it starts and every 6 hours. You choose to update or to skip that version. The download is checked against its SHA-256, and the new version starts the next time you open the program. Turned off, the program never contacts GitHub on its own |

Settings are in `%APPDATA%\Blood-Orquestator\config.json`, and the tasks next to it in `tasks.json`. For `cmd` it runs the program in the
`COMSPEC` variable, usually `cmd.exe`.

## Performance

Measured on one machine on 30 December 2026, with a 1280×780 window. Results vary with the machine:

| Test | Result |
|---|---|
| 4 idle consoles, blood off | under 0.5% of a core |
| 4 idle consoles, blood on | ~9% of a core |
| 9 idle consoles, blood on | ~10% of a core, 129 MB |
| Memory with 4 consoles | 125 MB |
| Simulating one frame of blood and turning it into text | 1.8 ms |
| Moving a console to its own window | 35 ms |
| Closing the window with 6 consoles | 0.07 s |

## How it is built

Each package in `src/` has a single responsibility, and most are pure functions tested without a window or
processes.

| Package | What it does | What it touches |
|---|---|---|
| `layout` | Tabs, mosaic, dividers and docking | nothing |
| `fluid` | Simulates the blood and turns it into characters | nothing |
| `markdown` | Turns Markdown into positioned text and boxes | nothing |
| `editor` | Text, caret, selection, undo and line wrapping | nothing |
| `minimap` | The document reduced to bars, and how it scrolls | nothing |
| `theme` | Palette and styles | nothing |
| `words` | The texts in each language | nothing |
| `store` | Settings, and reading and saving documents | files |
| `console` | `Session` is the process; `Screen`, what it shows | processes |
| `platform/win` | Dialogs, Explorer, title bar and window positions | Win32 |
| `app` | Joins it all: model, view, input and loop | chooses the layers |

Each window is a `Host`; `fleet.blood` coordinates them and passes consoles from one to another. The
view only draws the model and sends messages, which `actions.blood` carries out. Whatever depends on
the system is behind a `service` (`Settings`, `Desktop`, `TitleBar`, `Screens`), so supporting
another platform means writing another `layer`.

To add a language, add another value of `Words` in `src/words/words.blood`: the compiler tells you if a
text is missing.

The Blood code doesn't use `std.Unsafe`. The only C of our own is in `src/platform/win/native`: the
Windows dialogs, which are COM, and the position of the pointer and the windows.

## Build from source

You need [Blood 0.0.28](https://github.com/anomalyco/blood/releases), LLVM (`clang` and `lld-link`) and
the Visual Studio Build Tools with the Windows SDK. The first time, Blood downloads the packages pinned
in `package.lock`.

```sh
blood build orquestator.app.main -o blood-orquestator.exe
blood test
```

`pwsh -File tools/release.ps1` checks, tests, builds and packs a release in `dist/`. See
[CONTRIBUTING.md](CONTRIBUTING.md) for how to take part and [CHANGELOG.md](CHANGELOG.md) for what
changed.

## Known limits

- Loose consoles are always moved by the app, so they snap to the edges of the screen without a
  preview.
- When you close the main window, loose consoles stay open but can no longer be docked.
- Search and the warning when pasting several lines come from the terminal library and are only in
  English.
- The Markdown preview shows images from your disk, but not from the web, so that opening a document
  never contacts anyone; those can be opened with a click. SVG isn't supported and GIFs don't move.
- Windows doesn't let a console run as administrator inside a window that isn't, so they go in another
  one. Files can't be dropped on that window from the Explorer.
- `Ctrl+A` no longer reaches the program in the console; `Home` usually does the same there.
- You can't select text in the preview; in the editor you can.
- Only UTF-8 files up to 4 MB can be edited. The editor has no search.
- Open consoles aren't restored the next time you start the program.
- The current folder is known from the prompt of `cmd` and PowerShell. Other shells started inside them
  must announce it with OSC 7 or OSC 9;9.

## License

[MIT](LICENSE). The blood simulation and the Blood libraries keep their notices in
[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

This is an independent project, not affiliated with Blood or its authors.
