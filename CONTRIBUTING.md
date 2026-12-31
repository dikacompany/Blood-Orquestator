# Contributing

Thanks for your interest. Bugs, ideas and translations are all welcome.

## Before you send a change

1. Install what the [README](README.md#build-from-source) lists.
2. Keep each package to its one job. What can be a pure function goes in a package without `caps`, and
   what touches the system goes behind a `service`.
3. Add a test for what you change. Logic is tested without a window; `src/app/fleet_tests.blood` shows
   how to test the whole program with real consoles and hidden windows.
4. Run these, which must pass without warnings:

   ```sh
   blood check
   blood lint
   blood test
   ```

Don't use `std.Unsafe`. If something needs C, keep it small and in `src/platform`.

## Adding a language

Add a value of `Words` in `src/words/words.blood` and return it from `in_language` and `languages`.
The compiler tells you if a text is missing.

## Making a release

1. Change `version` in `src/app/package.blood` and `VERSION` in `src/app/update.blood`, and add its entry to `CHANGELOG.md`.
2. Run `pwsh -File tools/release.ps1`. It checks, tests and builds, and leaves the archive, its
   SHA-256 and the program on its own in `dist/`.
3. Tag the commit `vX.Y.Z` and attach the three files to the GitHub release, without renaming them. The
   `.exe` is the one that installed programs download to update themselves.
