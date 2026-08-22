# P3 — Legal metadata alignment

## Purpose

This P3 package aligns public ownership, creator attribution, and MIT license
metadata only after the authorized owner confirms the intended wording. It does
not provide legal advice and does not itself change the license.

## Approved public wording

| Location | Current wording | Role represented |
| --- | --- | --- |
| `README.md` | Flaha Agri Tech | Product owner |
| `README.md` | Rafat Al Khashan | Creator |
| `LICENSE` | Flaha Agri Tech and Rafat Al Khashan, 2026 | MIT copyright holders |

The ownership and creator wording is now aligned with the approved MIT notice.

## Approved decision

The approved MIT copyright notice is:

```text
Copyright (c) 2026 Flaha Agri Tech and Rafat Al Khashan
```

The repository retains the MIT license, identifies Flaha Agri Tech as product
owner, and credits Rafat Al Khashan as creator.

## Wording options for owner approval

These examples are decision templates, not legal recommendations.

### Approved wording

Use this wording consistently in public legal metadata:

```text
Copyright (c) 2026 Flaha Agri Tech and Rafat Al Khashan
```

## Approved implementation scope

After written approval, make the smallest consistent change set:

1. Update the MIT copyright notice in `LICENSE`.
2. Align the README ownership and creator lines to the approved wording.
3. Add a dated changelog entry that notes legal metadata alignment without
   describing private agreements.
4. Re-scan tracked text for outdated name variants.
5. Obtain a maintainer review before merging or publishing.

Do not add employee contracts, assignments, client records, identities, or
other private legal material to the repository.

## Approval record

Store the written confirmation in the organization’s approved records system,
not this public repository. Record only the reference needed for traceability:

| Field | Value |
| --- | --- |
| Authorized approver | Repository owner direction |
| Approval date | 2026-08-23 |
| Approved option or exact notice | Copyright (c) 2026 Flaha Agri Tech and Rafat Al Khashan |
| Source-record reference | Repository owner instruction |
| Implementing maintainer | FlahaCAD maintainer |

## Completion criteria

P3 is complete when the approved wording is consistent across `LICENSE`,
`README.md`, release metadata, and any distribution package.
