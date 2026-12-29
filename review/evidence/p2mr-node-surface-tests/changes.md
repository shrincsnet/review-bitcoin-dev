# Changes and sources — Add functional tests for P2MR package relay, P2P relay, weight, tx versions and decodescript

feature_p2mr.py submits only standalone version-2 spends to one node and reads testmempoolaccept results for allowed only. Add tests for submitpackage and ProcessNewPackage, P2P relay and template selection, vsize and weight assertions, version 1 and 3 spends, and full decodescript output.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr_node_surface.py` | New functional test for P2MR submitpackage, P2P relay and mining from the mempool, node-reported vsize and weight, version 1 and 3 spends with the TRUC child limit, and decodescript wrapper and address checks. | [FND-174312](https://shrincs.review/findings/FND-174312/) · [FND-275118](https://shrincs.review/findings/FND-275118/) · [FND-270997](https://shrincs.review/findings/FND-270997/) · [FND-274098](https://shrincs.review/findings/FND-274098/) · [FND-274045](https://shrincs.review/findings/FND-274045/) |
| `test/functional/feature_p2mr.py` | The spend builder now takes a transaction version (default 2) so matrix cases can build version 1 and version 3 spends. | [FND-274098](https://shrincs.review/findings/FND-274098/) |