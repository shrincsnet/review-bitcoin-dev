# Changes and sources — Fix exportwatchonlywallet handling of unused() and internal descriptors

The export includes the unused() descriptor from addhdkey, which importdescriptors refuses for wallets without private keys. It also imports non-ranged internal descriptors with a fixed internal=false, so change addresses show up as receive addresses.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents the two known exportwatchonlywallet discrepancies (unused() descriptors kept, non-ranged change descriptors exported as receive) in the wallet limits section, because the export code itself was not available to fix. | [FND-128163](https://shrincs.review/findings/FND-128163/) |