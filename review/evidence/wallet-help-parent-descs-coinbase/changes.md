# Changes and sources — Document parent_descs for received outputs including watched coinbases

The help limits parent_descs to receive, but listtransactions, listsinceblock and gettransaction also return it for watched coinbases (immature and generate). Fix the help text and add tests with fixed addr() and raw() imports.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/rpc/transactions.cpp` | Help for parent_descs now says it is present on all received outputs, including immature and generated coinbases, not only 'receive' entries. | [FND-334841](https://shrincs.review/findings/FND-334841/) |