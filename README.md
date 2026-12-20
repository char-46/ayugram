# AyuGram

![AyuGram Logo](.github/AyuGram.png)

[English | [Русский](README-RU.md) | [中文](README-ZH.md)]

AyuGram is a Telegram Desktop fork. This repository tracks
[Bush2021/ayugram](https://github.com/Bush2021/ayugram), which is based on
[AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop) and
[Telegram Desktop](https://github.com/telegramdesktop/tdesktop). It adds a
multi-backend credential layer on top of that codebase.

Upstream changes are merged into this fork and built with GitHub Actions.
Development builds are published on the [Nightly](https://github.com/char-46/ayugram/releases/tag/nightly)
prerelease. Versioned builds follow upstream releases.

## Multi-backend accounts

This fork adds per-account MTProto credentials. Each account keeps its own
`apiId`, `apiHash`, and DC options, and all accounts remain connected at the
same time. Authentication calls read credentials from the active account's
connection rather than from compile-time constants.

- `Backend::Info` holds `apiId`, `apiHash`, and DC endpoints, with JSON import
  and export. The official backend falls back to the values in `config.h`.
- `MTP::Instance::Fields` carries `apiId` and `apiHash`; each account owns one
  `MTP::Instance`.
- `auth.sendCode`, `auth.exportLoginToken`, `auth.initPasskeyLogin`, and the
  `initConnection` wrapper use the credentials of the active instance.
- `Main::Account` stores backend credentials in local prefs. Official accounts
  store no override and use the built-in credentials.

A **Backends** page under Settings > AyuGram lists the stored backends. A
backend can be added by pasting JSON or importing a `.json` file, and can be
removed from the same page. One backend is selected as the default; new
accounts added after that use its credentials, and its `dcOptions` list
replaces the data center list for those accounts. The page text is English
only.

Not implemented: QR import and account grouping in the account list. See
[MULTIBACKEND.md](MULTIBACKEND.md).

## Features from this fork

### Profile music covers

An album-cover card is shown below the music and balance pills in the profile.
Missing covers can be fetched, and the card can use colors from the cover.

### Qt 6 adjustments on Windows

The Windows build uses Qt 6. This fork adjusts CJK font fallback and Qt 6 popup
menu behavior. Translation language preferences are stored by language name so
they survive a move from a Qt 5 build to a Qt 6 build.

### Rare scripts on Windows

Characters missing from the interface font use Windows fallback fonts such as
Sans Serif Collection and Segoe UI Historic. Text in scripts including Linear A,
Tai Tham, Yi, and Bamum renders without extra fonts. Windows 10 has no Sans Serif
Collection, so some of these scripts still show boxes there.

### OpenAI translation

Message translation can use OpenAI or a compatible service. The model, API
endpoint, API key, system prompt, and translation prompt are configurable, and
both Responses and Chat Completions endpoints are supported. The API key is
saved in encrypted local settings. Selecting an external provider shows what
data is sent and where.

### CJK spacing

A space is added between Chinese or Japanese characters and Latin letters or
digits, following pangu.js. In messages, captions, link previews, chat list
previews, and notifications the change affects display only; quotes, copied
text, and the stored message keep the original text. Separate options add
spaces to messages you send or edit. Code, links, mentions, hashtags, and custom
emoji are unchanged.

### Original date of forwarded messages

The "Forwarded from" line shows when a message was first sent, for example
"Forwarded from Durov • Mar 12 at 14:30". The bubble timestamp still shows when
the message arrived. The original time includes seconds when Show Message
Seconds is enabled, in AyuGram's Chats settings under Messages.

### Settings backup

Export Settings and Import Settings on the Other page save and restore one JSON
file. It contains Telegram Desktop settings, experimental settings, keyboard
shortcuts, local settings for each logged-in account, AyuGram settings, and
message filters. Window positions, devices, the download folder, and interface
scale stay on the device. The API key and proxies are included only when
selected, as plain text. Importing first saves the current settings to
`tdata/ayu_backups`, then restarts the app. Privacy, folders, and other cloud
settings are stored by Telegram and are not part of the file.

### Selecting a range of messages

When unselected messages sit between selected ones, the selection bar offers
Select Between. It selects every message from the first selected message to the
last. Missing messages in the range load automatically, including in topics and
comment threads. At most 100 messages can be selected; a larger range leaves the
selection unchanged and shows a notice.

### Messages in common groups

Another user's profile shows Messages in Common Groups when you share a group.
It lists their 20 most recent messages from each common group, newest first.
Clicking one jumps to that message. Channels are not searched.

### Mention by ID

Typing @ and a user ID, such as @123456789, suggests that user. In groups with
Hide Members enabled, non-admins otherwise see only admins in the mention list,
so an ID allows mentioning a member without a username. Only known users are
suggested, such as contacts or profiles you have opened. The result inserts the
name, or the @username when one exists.

### Updates

AyuGram downloads updates in the background and installs them on restart,
including rebuilds of the same version such as `v7.5.2-r1`. The Update channel
setting selects the source:

| Channel | Installs |
| --- | --- |
| Stable | Releases |
| Beta | Releases and prereleases following Telegram Desktop beta versions |
| Nightly | All of the above and every dev-branch build |

AyuGram does not downgrade automatically. Changing the channel or turning off
Update automatically discards an already downloaded update. Locally compiled
builds do not update, and no update check runs while an MTProto proxy is active.

### Privacy and external requests

This fork removes AyuGram's remote configuration service and crash-report upload
paths. Update checks download files only from this repository's
[Update files](https://github.com/char-46/ayugram/releases/tag/updates)
prerelease on GitHub, every 8 to 16 hours. Update automatically can be disabled
in settings.

- External translation and GIF search show a notice before sending data.
- A user's registration date is estimated locally from the user ID. Asking a bot
  for a more precise date is optional and shows what will be sent.
- Fetching missing music artwork from the iTunes Search service is off by
  default. The setting describes which track information is sent when enabled.
- Language packs are cached, with network refreshes limited to once per day.
- Send Usage Statistics controls reports about channel post view time, opened
  links and media, and music listening time. Ghost mode's Don't Read Messages
  also stops these reports and skips marking featured sticker and emoji packs as
  read.
- Telegram's AI rewriting is unavailable in secret chats. Automatic rewriting
  elsewhere requires Telegram Premium.
- Don't Sign In to Telegram Sites opens Telegram's own websites without the
  login token added by Telegram.
- Disable Global Search stops the chat list from requesting public chats and
  channels that match the query.
- Link Opening Rules remove listed parameters from opened links, such as
  `utm_source` or YouTube's `si`, and can redirect domains, for example
  old.reddit.com for reddit.com. No rules are set by default. Messages keep the
  original link.

### Other changes

- Ads have three modes: Show Ads, Camouflage, and Strict Block. Camouflage
  requests ads but hides them; Strict Block skips ad requests.
- Domains used by Improve Link Previews can be edited as rules, one per line,
  such as `x.com fixupx.com`. A `*.` prefix covers subdomains and can keep them.
- Session details show API ID, platform, creation date, whether the session
  accepts secret chats and calls, and the server region.
- Compatibility updates preserve AyuGram settings as upstream UI code changes,
  including the gift button toggle and filtering out sticker packs that have not
  been added.
- Reply to Forward is available for standard forwards. It is hidden in secret
  chats and for messages this fork forwards by copying or reuploading.
- The build tooltip includes the source commit hash.

### Secret chats (development builds)

Secret chats were added after v7.2.9 and are available in development builds.
They include text and media messages, encryption key comparison, self-destruct
timers, and encrypted local storage. The v7.2.9 release does not include this
feature.

## Downloads and updates

### Development builds

The [Nightly](https://github.com/char-46/ayugram/releases/tag/nightly)
prerelease contains the newest dev-branch build, which may include features
added since the latest release.

| System | Download |
| --- | --- |
| Windows x64 | `AyuGram_nightly_windows_x64.zip` |
| macOS, Apple silicon | `AyuGram_nightly_macOS_arm64.zip` |

Extract the whole archive. Windows builds include a `modules` folder that must
stay beside the executable. Choose Nightly as the update channel to keep
receiving these builds.

### Releases

Versioned packages are listed under
[Releases](https://github.com/char-46/ayugram/releases). Windows package names
contain `_windows_x64`, and macOS package names contain `_macOS_arm64`. macOS
packages run on Apple silicon with macOS 12 or later. Older releases also
include a `_Qt6_win10+` Windows package; the `_windows_x64` package in those
releases uses Qt 5.

### Building from source

See the build instructions for [Windows](docs/building-win.md),
[macOS](docs/building-mac.md), and [Linux](docs/building-linux.md).

For upstream AyuGram packages distributed through Winget, Scoop, Homebrew, or
Linux package repositories, see the
[upstream download instructions](https://github.com/AyuGram/AyuGramDesktop#downloads).

## Features inherited from AyuGram

- Configurable ghost mode
- Deleted and edited message history, with anti-recall
- Font and appearance customization
- Streamer mode
- Local Telegram Premium appearance
- Message translation
- Media preview and quick reactions with force click on macOS

Shared features are described in the
[AyuGram documentation](https://docs.ayugram.one/desktop/).

<details>
  <summary>Preview</summary>
  <table>
    <tr>
      <td><img src='.github/demos/demo1.png' width='268' alt='Preferences'></td>
      <td><img src='.github/demos/demo2.png' width='268' alt='AyuGram Options'></td>
      <td><img src='.github/demos/demo3.png' width='268' alt='Message Filters'></td>
    </tr>
    <tr>
      <td><img src='.github/demos/demo4.png' width='268' alt='Appearance'></td>
      <td><img src='.github/demos/demo5.png' width='268' alt='Chats'></td>
    </tr>
  </table>
</details>

## Credits

### Telegram clients

- [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop)
- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop)
- [64Gram](https://github.com/TDesktop-x64/tdesktop)
- [Forkgram](https://github.com/forkgram/tdesktop)
- [Nnngram](https://github.com/NextAlone/Nnngram) for user ID and registration
  date reference points

### Libraries

- [JSON for Modern C++](https://github.com/nlohmann/json)
- [SQLite](https://github.com/sqlite/sqlite)
- [sqlite_orm](https://github.com/fnc12/sqlite_orm)
- [androidx sources](https://github.com/androidx/androidx)

### Icons

- [Solar Icon Set](https://www.figma.com/community/file/1166831539721848736)

### Bots

- [TelegramDB](https://t.me/tgdatabase) for username lookup by ID, until free
  inline mode closed on 2 April 2026
