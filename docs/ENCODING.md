# Encoding policy

## Current contract

FlahaCAD remains an MBCS application because its persisted drawing-data
structures contain legacy `char` arrays. ObjectARX 2018 APIs use UTF-16
(`ACHAR`), so conversions occur only at the API boundary through
`LegacyArxCompat.h`.

## Supported input

- ASCII text is supported for layer names, labels, tags, block names, and point
  descriptions.
- Non-ASCII text is converted through the active Windows ANSI code page. It may
  be represented correctly only when that code page supports the characters.
- A conversion must never overrun the destination buffer. Values that exceed a
  fixed legacy buffer are rejected by the relevant UI or extraction helper.

## Deferred Unicode migration

Migrating persisted `char` fields to UTF-16 changes drawing-resident data and
requires a versioned migration, backward-compatibility tests, and explicit
approval. It is not included in the current remediation work.

## Validation

Before claiming support for a non-ASCII language, test entry, display,
save/reopen, audit/recover, and proxy display using a drawing created with the
target Windows code page.
