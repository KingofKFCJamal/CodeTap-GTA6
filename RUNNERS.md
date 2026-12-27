# CodeTap v1.0.0-runner.1

Windows x64 prerelease for existing ViceHook installations. Targets GTA VI story mode build 1.0.2.1. [Stable release](https://github.com/KingofKFCJamal/CodeTap-GTA6/releases/tag/v1.0.0)

## Install the preview

Close the game and back up CodeTap.asi outside the mods folder. Copy the preview CodeTap.asi beside the active ViceHook.dll. Keep one copy of CodeTap. Start the game and check the current ViceHook.log for "CodeTap runner preview entering". Restore the previous ASI to roll back.

- VODKA RDNA, larp-more-better, LarpCity, VIctory and Tequila users should use the mods folder that writes the current ViceHook.log.
- Coroq and Kelvaroq require a working ViceHook or bridge setup before installing this ASI.
- Native Linux .so loaders and runners without Windows ViceHook support cannot load this build.

## Match runner controls

The defaults use F to interact, arrows to move and Enter to confirm. If these differ, copy CodeTap.example.ini to CodeTap.ini beside ViceHook.dll and edit the decimal Windows virtual-key values. Use distinct keys. Supported choices are A through Z (65 through 90), arrows (37 through 40), Enter (13), Shift (16) and Space (32). For example, use Confirm=32 for Space. HoldMs accepts 60 through 200 milliseconds. Restart after changes. The INI only configures CodeTap and does not change the runner settings.

Wait for READY and type four digits. Do not press Enter. F2 closes the panel until the next interaction.

## Validation

All nine imported ViceHook functions were present in 0.6.1 and 0.35.0. Startup and custom binding loading passed 150-tick vhsim checks. Live input, screen capture, focus and rendering on individual runners remain unverified. A visible game window with keyboard support is required. Report issues with runner name, version, ViceHook version and the last CodeTap log messages.
