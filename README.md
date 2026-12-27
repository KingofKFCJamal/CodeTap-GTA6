[Runner compatibility prerelease and installation guide](RUNNERS.md)

# CodeTap

![CodeTap keypad beside a safe](art/CodeTap-Banner.png)

Type four-digit safe codes with the number row or numpad in GTA VI story mode. CodeTap sends the digits automatically after the fourth keypress. Leading zeros and repeated digits work.

[Download CodeTap for Windows x64](https://github.com/KingofKFCJamal/CodeTap-GTA6/releases/tag/v1.0.0-runner.1)

## Install

1. Set up [ViceHook](https://github.com/0x000NULL/vicehook) with your Windows VODKA runner.
2. Extract the ZIP. Copy CodeTap.asi into the active runner's mods folder beside ViceHook.dll.
3. Start the game or press Insert to reload plugins if you use the default ViceHook binding.

## Use

- Press F or controller Y at the Enter Code prompt. Wait for READY on the right.
- With a blank safe display, type the code using the top row or numpad with Num Lock on. Skip Enter. Leave the movement keys alone while CodeTap sends the digits.
- Backspace edits the buffer before playback. During playback it cancels the remaining keys. Digits already entered on the safe stay there.
- F2 closes the panel. Leave the keypad and interact again to reopen it.

## Compatibility

Designed for the four-digit safe views with a green display and a 3 by 4 keypad. Other layouts, including door panels, are unverified. Bindings are configurable through CodeTap.ini. The game must have focus.

CodeTap checks a small central screen region locally after interaction to locate the keypad and highlighted button. It does not save or upload frames. Lighting, camera angle or an obstructed keypad can interrupt tracking. If the display and overlay disagree, close the panel with F2 and clear the safe before trying again.

To uninstall, close the game and remove CodeTap.asi from mods.

## Build from source

The [plugin entry point and input handling](src/CodeTap.cpp), [keypad detection](src/Safe.h), and [overlay](src/Keypad.h) are in [src](src). The two required ViceHook headers are in [vendor/vicehook](vendor/vicehook) under the [ViceHook MIT license](ViceHook-LICENSE.txt).

Install Visual Studio or Build Tools with Desktop development with C++ and a Windows SDK. Run `build.cmd` from the repository root on Windows x64. The script builds the import library from `src/ViceHook.def`, compiles the plugin, and runs [synthetic keypad and navigation tests](tests/KeypadTests.cpp). The output is `build/CodeTap.asi`. The game is only needed to test live input and camera tracking.

