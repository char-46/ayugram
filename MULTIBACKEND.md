# AyuGram Multi-Backend

A fork of `Bush2021/ayugram` that lets one client keep accounts from several
MTProto backends online at once, without re-entering API credentials per
account. Add a backend once, then add accounts on it, like adding a homeserver
in Element.

## What changed

- `backend/` — a `Backend::Info` value type (apiId, apiHash, DC endpoints),
  JSON import/export, and an `Official()` factory that falls back to the
  compile-time `config.h` credentials.
- `MTP::Instance::Fields` gained `apiId` / `apiHash`; each account owns one
  `MTP::Instance`, so credentials are per-account.
- Authentication calls (`auth.sendCode`, `auth.exportLoginToken`,
  `auth.initPasskeyLogin`, and the `initConnection` wrapper) now read the
  credentials from the active instance instead of the global constants.
- `Main::Account` stores backend credentials in its local prefs and injects
  them when the instance starts. Official accounts store nothing and use the
  built-in credentials.

Because the multi-account model in tdesktop already starts one `MTP::Instance`
per account and keeps them all connected, all accounts stay online and receive
updates simultaneously.

## Credential model

```
Backend = { apiId, apiHash, dcOptions[] }
```

- Official backend: fields empty in the UI → `Backend::Official()` supplies
  the `config.h` values and built-in DC list.
- Custom backend: imported once from a backend config / QR, stored in the
  account prefs.

Every new account on a backend references that backend; the user never
re-types apiId/apiHash when adding another account.

## Status

Core plumbing, credential injection, custom DC injection and a backend
management page (Settings > AyuGram > Backends) are implemented. The page
adds backends from pasted or file JSON, removes them, and selects the
default backend that new accounts use. Not yet implemented: QR import,
account grouping in the account list, and localized page text.

## Build

This project follows `Bush2021/ayugram` build instructions. See `AGENTS.md`
and `docs/building-*.md`.
