# Running without installing

This build can run next to an installed Telegram Desktop or AyuGram without
modifying or replacing it. Two mechanisms are used: portable data location and
an optional URL-scheme registration toggle.

## Portable data location

Telegram Desktop and this fork check for a directory named
`TelegramForcePortable` next to the executable. When it exists, the working
directory is moved into that folder, so all account data is written there
instead of under `%APPDATA%`.

Layout for a portable copy:

```
AyuGramPortable/
  AyuGram.exe
  modules/
  TelegramForcePortable/
    tdata/
    ayudata.db
```

Create the marker before first launch. `tdata` is created by the application.

```powershell
New-Item -ItemType Directory -Path "AyuGramPortable\TelegramForcePortable" -Force
```

The application keeps its own `tdata`, `ayu_settings.json`, `ayudata.db`, and
language cache inside the marker directory. An installed Telegram Desktop or
AyuGram in `%APPDATA%\Telegram Desktop` or `%APPDATA%\AyuGram Desktop` is not
read or written.

The original executable and `modules` folder must stay together. The Windows
build loads Qt plugins and codecs from `modules` relative to the executable.

## Keeping the installed client's links

On first run tdesktop registers the `tg://` and `tonsite://` URL schemes. To
avoid taking these away from an installed client, enable the
`skip-url-scheme-register` option before launching the portable copy. It is
listed in Settings > Experimental and can also be set in the options file:

```
TelegramForcePortable/tdata/experimental_options.json
```

```json
{
  "skip-url-scheme-register": true
}
```

With this option the portable copy does not change protocol associations. Links
continue to open in whichever client owns them.

## Choosing a backend profile

The portable folder is independent of the profile in an installed client. To
run several profiles, make one portable copy per profile:

```
AyuGram-official/
  AyuGram.exe
  modules/
  TelegramForcePortable/tdata/
AyuGram-custom/
  AyuGram.exe
  modules/
  TelegramForcePortable/tdata/
```

Each copy has separate credentials, accounts, and local history. Copies can be
started at the same time because each owns its own working directory.

## Updating

Locally compiled builds do not use the AyuGram auto-update feed. To update,
replace `AyuGram.exe` and the `modules` folder and keep the
`TelegramForcePortable` directory. The account data stays intact.

## Removing

Delete the portable folder. Nothing is written outside it unless the URL-scheme
toggle was left off, in which case the `tg://` and `tonsite://` associations
point to the deleted path and must be reassigned in Windows settings.
