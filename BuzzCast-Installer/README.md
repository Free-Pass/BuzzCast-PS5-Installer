# BuzzCast PS5 Installer 1.0 · Beta 2 test build

This experimental installer runs in English. It recognises the standard PS5SX3 1.0 build and this project's BuzzCast v1 and v2 builds. It checks files offline. The separate installer still needs hardware validation. Back up your installation before testing.

## Install

1. Close PS5SX3. Extract the installer ZIP and transfer only PPSA99468 to /data/homebrew/ with PS5Upload or FTP. Keep PPSA99303 separate. Stop if another app uses the installer ID. If you have the Portuguese Beta 1 installer, replace its PPSA99468 files with the English ones.
2. Launch BuzzCast PS5 Installer. The initial scan is read-only. If you see **Ready to play**, close the installer with the PS button and launch your game.
3. Press Square to scan again. On the original version or v1, press Cross to install v2. On v2, Triangle offers to restore the bundled standard 1.0 executable. Release the button, then press Cross to confirm or Circle to cancel. Keep the installer open until it finishes. Allow 250 MB of additional free space.
4. In PS5SX3, open Settings → BuzzCast and choose Automatic. Select 8 for six players. Start a compatible Buzz! game, press L1 + R1 + touchpad and open Game → BuzzCast. Scan the QR code on each phone and choose a seat. Use a trusted private network. The HTTP service runs during compatible games without a password. Never expose port 8765 to the internet.

## Recovery

The installer checks the SHA-256 of eboot.bin and reads rpcs3/config/launcher.txt and legacy flags in the standard location. It cannot verify game, network or firmware compatibility. If access fails, check whether your launcher allows reading /data/homebrew/. Unknown builds are blocked.

Before a confirmed change the installer saves the current executable in /data/buzzcast-installer/ as official.bak, v1.bak or v2.bak. An identical backup can be reused. Restore from v2 always uses the bundled original 1.0 executable. An interrupted operation may leave eboot.buzzcast.tmp in the emulator folder. Verify the installed version and your backups before retrying.

## Build

Based on https://github.com/drakmor/ps5-native-app-boilerplate at 470695e0c557f99ff2df0e36e4df713c5e636526 (GPL-3.0-or-later). SHA-256 uses Mbed TLS 3.6.7. On Linux use LLVM 22 and place the Mbed TLS headers in include and the PS5SX3 tools/ps5/installer build of libmbedtls_all.a at hash.a. Run `APP_STATIC_ARCHIVES=hash.a APP_INCLUDE_PATHS=include bash tools/build.sh Folder`. Copy the original standard PS5SX3 1.0 and patched v2 executables into the output assets folder as official.dat and v2.dat respectively. Check the expected hashes in src/core.hpp. The English UI assets are included and can be regenerated with `swift ui.swift` on macOS.

See https://github.com/Free-Pass/BuzzCast-PS5-Installer for credits, licences, the PS5SX3 patch and build instructions.
