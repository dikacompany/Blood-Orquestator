# Changelog

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
[Semantic Versioning](https://semver.org/).

## [0.4.0] - 2027-01-01

### Added

- The `bo` command: typed in any folder, in a terminal or in the Explorer address bar, it opens a console there in the window that is already open.
  *Add to PATH* in the settings installs it for the user.
- `--join` hands the paths to the window that is already open instead of opening another.

### Changed

- A double click on the path of a new console selects all of it.

## [0.3.0] - 2026-12-31

### Added

- A setting for how many frames per second the blood runs at without the focus, down to a full stop.
- Consoles as administrator: from the settings or when typing the path, in another window marked `ADMIN`.
- `Ctrl+A` selects all the text of a console, also what scrolled away, and `Ctrl+C` copies it.
- A button to save the Markdown file being edited.
- A to-do list in a tab of its own, with urgent and finished tasks, grouped by project (`Ctrl+Shift+K`).
- Updates: when there is a new release on GitHub, the program offers to download it and take its place, or
  to skip it. It can be turned off in the settings.
- `--shell cmd|powershell|pwsh` chooses the shell of the consoles opened from the command line.

### Changed

- Typing or pressing `Esc` drops the selection of a console.
- The settings scroll when the window is too short for them.

### Fixed

- `Ctrl+V` pastes in the path of a new console and in the name of a console.
- The selection of a console no longer comes back after copying it.
- The mouse wheel scrolls the side bar and the other lists of the window.

## [0.2.0] - 2026-12-31

### Added

- Windows PowerShell and PowerShell 7 consoles, next to `cmd`. Choose one when opening a console, or set
  the usual one in the settings; saved folders remember theirs.

## [0.1.0] - 2026-12-30

First public version, for Windows.

### Added

- Consoles on ConPTY in a mosaic that arranges itself, with tabs, named consoles and saved folders.
- Dividers that move together when aligned, or one piece at a time with `Shift`.
- Consoles that can be dragged to a window of their own and back without interrupting their program.
- Markdown viewer and editor with images, live preview, minimap and protection for unsaved changes.
- Markdown files and folders that open when dropped on the window.
- Liquid ASCII blood behind the text, ported from blood-lang.org.
- Translucent window, English and Spanish, and windows that keep running while they are moved.
