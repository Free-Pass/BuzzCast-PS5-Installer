<div align="center">
<img src="icon0.png" width="100" alt="BuzzCast five-button buzzer">

# BuzzCast PS5 Installer

**Play Buzz! on PS5SX3 with up to eight phones as buzzers.**

[Download the experimental installer](https://github.com/Free-Pass/BuzzCast-PS5-Installer/releases/tag/v1.0.0-beta.1) · [Guia em português](#guia-em-português) · [Credits](#credits) · [Source](#source-and-licences)
</div>

![Installer preview showing Ready to play, BuzzCast v2 and an eight-player limit](preview.png)

*These previews are translated into English. Beta 1 runs in Portuguese. “Tudo pronto” means “Ready to play” and confirms that BuzzCast v2 is installed with automatic mode enabled. Test the connection by joining a game from a phone.*

This community project brings [bacoinz’s BuzzCast](https://github.com/bacoinz/BuzzCast) phone controls to [PS5SX3](https://github.com/Swordpdf/PS5SX3). The console hosts the controller page during a compatible game. Each player scans a QR code and picks a seat in their browser. No computer or phone app is needed during play.

> [!IMPORTANT]
> **Experimental release.** The in-game integration has been used on a PS5. The separate installer passed local file tests and still needs on-console validation. Back up your existing installation first. Only the standard PS5SX3 1.0 build and this project's v1 and v2 builds are recognised. Fast builds and unknown versions are blocked.

## Install on PS5

1. Start with a working PS5SX3 1.0 installation in `/data/homebrew/PPSA99303/`. Close the emulator. Your homebrew launcher must allow the installer to access that folder.
2. Get **BuzzCast-PS5-Installer-1.0.zip** from [Releases](https://github.com/Free-Pass/BuzzCast-PS5-Installer/releases). Extract it and transfer **PPSA99468** into `/data/homebrew/` with PS5Upload or FTP. Keep both folders side by side. Stop if another app already uses that ID.
3. Open **BuzzCast PS5 Installer**. The first scan is read-only. If it says **Tudo pronto**, close the installer. You are ready to start the game.
4. On the original version or v1, press **✕**, release it and press **✕** again to install v2. **○** cancels. Allow 250 MB of additional free space and keep the installer open until it finishes.

| 1 · Original emulator detected | 2 · Confirm the change |
| --- | --- |
| ![Preview of PS5SX3 1.0 detection](official.png) | ![Preview of install confirmation](install.png) |

## Connect your phones

1. In PS5SX3, open **Settings → BuzzCast** and choose **Automatic**. Select **8** for five to eight players, including groups of six. Use **4** for games that accept a single receiver. The game determines the actual player limit.
2. Start a compatible Buzz! game. Press **L1 + R1 + touchpad** and open **Game → BuzzCast**.
3. Connect each phone to the same trusted local network as the PS5. Scan the QR code or open `http://<PS5-IP>:8765/` and choose a different seat on each phone. Press **✕** on the controller to resume.

The local HTTP service has no password or encryption. Anyone on the network may be able to join. Keep port 8765 off the public internet.

## Updates and recovery

| On screen | What to do |
| --- | --- |
| **BuzzCast desligado** | Enable Automatic in PS5SX3 and restart the game. |
| **Sem acesso** | The installer could not read the installation. Check launcher access. |
| **Definições por verificar** | Check settings in PS5SX3. Custom data paths may prevent detection. |
| **Versão desconhecida** | Leave the executable in place. Wait for a compatible release. |

**□** scans again. An official emulator update can replace the modified executable. The installer checks files offline and never downloads updates.

The installer backs up the current executable in `/data/buzzcast-installer/` before replacing `PPSA99303/eboot.bin`. It leaves games, saves and settings in place. From v2, **△** then **✕** restores the bundled standard 1.0 executable. It does not roll back to v1.

## Guia em português

1. Fecha o PS5SX3 1.0 normal e guarda uma cópia da instalação. Descarrega o ZIP do instalador em [Releases](https://github.com/Free-Pass/BuzzCast-PS5-Installer/releases).
2. Extrai e envia apenas a pasta **PPSA99468** para `/data/homebrew/` pelo PS5Upload. Mantém a pasta **PPSA99303** separada. Se o identificador já estiver ocupado, cancela.
3. Abre o instalador. Se aparecer **Tudo pronto**, fecha-o e inicia o jogo. Para instalar na versão original ou atualizar a v1, prime **✕**, solta e confirma com **✕**. Reserva 250 MB adicionais. **○** cancela e **□** volta a verificar.
4. Em **Settings → BuzzCast**, escolhe **Automatic** e o limite de 4 ou 8. Para seis pessoas escolhe **8**. Dentro do jogo, prime **L1 + R1 + painel tátil** e abre **Game → BuzzCast**.
5. Cada pessoa lê o código QR e escolhe um lugar no telemóvel. Usa uma rede privada de confiança. O serviço HTTP não tem palavra-passe. Nunca exponhas a porta 8765 à Internet.

A integração foi usada numa PS5. O instalador independente ainda precisa de validação na consola. **△** e depois **✕** repõem o executável original 1.0. Uma atualização oficial pode substituir o BuzzCast. Se a versão for desconhecida, aguarda uma edição compatível.

## Credits

- **[bacoinz](https://github.com/bacoinz/BuzzCast)** created BuzzCast and its browser controller. This port adapts the phone interface for local play on PS5.
- **Phillow, Bushigan and sword** created [PS5SX3](https://github.com/Swordpdf/PS5SX3#credits). **sl1kz** designed its menu icons.
- **[RPCS3 developers and contributors](https://github.com/RPCS3/rpcs3)** built the PlayStation 3 emulator behind PS5SX3.
- **[BlackBearReloaded / drakmor](https://github.com/drakmor/ps5-native-app-boilerplate)** provided the native app framework. Thanks to [Project Nayuki](https://www.nayuki.io/page/qr-code-generator-library) for QR generation, [Mbed TLS](https://github.com/Mbed-TLS/mbedtls) for SHA-256 and the [PS5 SDK contributors](https://github.com/ps5-payload-dev/sdk).
- **Free-Pass** maintains this independent installer and PS5 integration. Please report installer issues [here](https://github.com/Free-Pass/BuzzCast-PS5-Installer/issues), including your build and the exact message. Leave out personal data, QR codes and network addresses.

## Source and licences

- [Installer source, build tools, UI and tests](Installer-source.zip) · [GPL-3.0-or-later](LICENSE). See the included README and NOTICE for build instructions and third-party notices.
- [PS5SX3 integration patch](PS5SX3-BuzzCast-v2.patch) · [GPL-2.0-only](LICENSE-PS5SX3). The release includes the original PS5SX3 source snapshot. [Submodule revisions](Submodules.txt) are pinned by the upstream commit.
- [BuzzCast phone interface](https://github.com/bacoinz/BuzzCast/tree/0de7564) · [MIT, © 2026 bacoinz](LICENSE-BuzzCast).

To inspect or build the emulator changes, save the patch beside a fresh checkout and run the following. Follow the build instructions in the checkout and the new BUZZCAST.md for component tests.

```sh
git clone https://github.com/Swordpdf/PS5SX3.git
cd PS5SX3
git checkout e28d7deea6a920f7382c534c14446a73d58a63e3
git submodule update --init --recursive
git apply ../PS5SX3-BuzzCast-v2.patch
```

This unofficial project is independent of Sony and the upstream teams. No games or console firmware are included.
