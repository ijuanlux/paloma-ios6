# 🕊️ Paloma

**An unofficial WhatsApp client for iPads stuck on iOS 6.** It links to your account as one more device, the way WhatsApp Web does, and talks to the network by itself: no Mac, no server, no bridge in between.

Written in Objective-C (UI) and Rust (protocol), for a 2011 iPad 2 with 512 MB of RAM.

> [!WARNING]
> **Paloma is not made, endorsed or supported by WhatsApp or Meta.** Unofficial clients go against WhatsApp's Terms of Service and **your account could be restricted or banned**. Use it at your own risk, preferably not with a number you can't afford to lose.

[Español más abajo](#español)

## What it does

- Chats and groups, replies, reactions, polls, edits, search, archive, "typing…" and read receipts
- Photos, videos, voice notes (record and play), documents, stickers, status updates
- GIFs that play inside the chat, plus a GIF picker (bring your own free [GIPHY API key](https://developers.giphy.com))
- Built-in camera and camera roll, and a photo viewer with zoom and rotation
- Themes, wallpapers and its own section in the Settings app

It does **not** do calls or push notifications: messages arrive while the app is open, and for a few minutes after you leave it.

## Requirements

- A **jailbroken** iPad on **iOS 6**. Tested on one device only: iPad 2 (iPad2,1) on iOS 6.1.3. Other armv7 iPads may work, nobody has checked.
- The app is in **Spanish** only for now. Translations welcome.

## Install

Download the `.deb` from [Releases](../../releases), copy it to the iPad and run, as root:

```sh
dpkg -i paloma_1.0.1_iphoneos-arm.deb
```

Open Paloma and scan the QR code from your phone: WhatsApp › Linked devices › Link a device. To uninstall, unlink from inside the app first, then run `dpkg -r io.github.ijuanlux.paloma`.

## Your data

Everything stays on the iPad, in `/var/mobile/Library/Paloma`: session keys, chats and downloaded media. **It is not encrypted**, and a jailbroken iPad with the default root password is open to anyone on your network. Change that password before linking your account. There is no telemetry. If you add a GIPHY key, GIF searches go to GIPHY.

## Build

On a Mac with Xcode, [rustup](https://rustup.rs) and `ldid` (`brew install ldid`):

```sh
scripts/setup.sh    # fetches whatsapp-rust and Opus at pinned versions
scripts/build.sh    # build/paloma_1.0.1_iphoneos-arm.deb
```

| Folder | What's inside |
|---|---|
| `app/` | The UI, in Objective-C with no storyboards. Names and comments are in Spanish |
| `core/` | Rust bridge between the UI and whatsapp-rust: JSON events out, C functions in |
| `shims/` | What modern Rust needs and iOS 6 lacks, and the custom armv7 target |
| `ring-armv7/` | ARM crypto assembly adapted to Mach-O |
| `sdk-stubs/` | Minimal linker stubs so current Xcode links for iOS 6 |

## Español

**Cliente no oficial de WhatsApp para iPads que se quedaron en iOS 6.** Se vincula a tu cuenta como un dispositivo más, igual que WhatsApp Web, y funciona solo, sin ordenador de por medio.

**No lo hace ni lo respalda WhatsApp ni Meta.** Usar clientes no oficiales va contra sus condiciones y **pueden restringirte o bloquearte la cuenta**. Es cosa tuya.

Hace falta un iPad con **jailbreak** en **iOS 6**; está probado solo en un iPad 2 con iOS 6.1.3. Baja el `.deb` de [Releases](../../releases), instálalo como root con `dpkg -i paloma_1.0.1_iphoneos-arm.deb`, abre Paloma y escanea el código desde el móvil, en Dispositivos vinculados. Antes, cambia la contraseña de root del iPad: los chats se guardan sin cifrar.

## Licence

MIT. Third-party code and licences: [THIRD_PARTY.md](THIRD_PARTY.md). WhatsApp is a trademark of its owner; it is mentioned here only to say what Paloma talks to.
