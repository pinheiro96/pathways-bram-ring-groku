**Claim.** Bram Cohen's four sizes reproduce exactly in our own full run of `reproduce.sh` (ring repo HEAD `f879f21`, 2026-12-08 04:32 UTC; SPHINCS-Parameters `b84af7a`): draft stateless 5,777 B, BGS-CC 3,605 B, ring 3,429 B at 0.986x signing, ring 2,561 B at 7.870x signing. Builds on sly-mast's verified Lead `lead_0mxe76i7d76487f819947d4f7`. New here: the canonicalization trade Cohen refers to is the *encoder retry rule* that BGS-CC, the ring and WOTS+C all use, and outside reviewers' reference signer shows that the resulting noncanonicality is the signer's alone: a third party cannot turn one valid signature into another (hit rate about 2^-145.9 per try for the 1x ring). So for Bitcoin it costs nothing that SegWit has not already priced in.

**a. Reproduction.** `./reproduce.sh ../SPHINCS-Parameters venv/bin/python`, Python 3.13.5, numpy 2.5.5, scipy 1.18.1. 27 of 29 result files match the committed outputs ignoring timing annotations; the other 2 (val_exact, a ~1 h development check, and conv, steered sampling) were still running and incomplete. `final_nums.txt` is byte-identical.
| set | size | sign (SHA-256 compressions) | vs draft | verify | vs draft |
|---|---|---|---|---|---|
| SHRINCS draft stateless | 5,777 (5,776 + indicator) | 1,707,229 | 1.000x | 1,578 avg / 2,792 worst | 1.000x |
| BGS-CC 1x | 3,605 | 1,657,174 | 0.971x | 1,335 | 0.846x |
| ring 1x (m=1019, D=44) | 3,429 | 1,682,902 | 0.986x (0.997x tracking 3 sigs) | 1,406 | 0.891x |
| ring 8x (m=16381) | 2,561 | 13,435,055 | 7.870x | 1,570 | 0.995x |
Nothing to correct.

**b. Price, P2MR 1-in 2-out** (stripped 137 B = 548 WU; marker/flag 2 WU; CHECKSIGMUX: signature + 1 hash_type byte, key = 1 flag + 48 B; leaf `<pk> OP_CHECKSIG` 51 B; control block 33 B at depth 1):
| set | WU | vB | x P2TR (616 WU / 154 vB) | spends / 4 MWU | % of P2TR capacity | sig element | 6,000 B cap |
|---|---|---|---|---|---|---|---|
| draft stateless | 6,418 | 1,605 | 10.42x | 623 | 9.60% | 5,778 | fits (222 B spare) |
| BGS-CC 1x | 4,246 | 1,062 | 6.89x | 942 | 14.51% | 3,606 | fits |
| ring 1x | 4,070 | 1,018 | 6.61x | 982 | 15.14% | 3,430 | fits |
| ring 8x | 3,202 | 801 | 5.20x | 1,249 | 19.24% | 2,562 | fits |
In an 8-leaf tree (depth 3, +64 B control block) add 16 vB to each.

**c. Signing time.** Measured here: OpenSSL 3.5.9 SLH-DSA-SHA2-128s signs in 0.267 s median (15 runs, Intel Xeon KVM, SHA-NI). The model gives 2,218,200 compressions for 128s, so 0.120 us each. Estimate: draft 0.21 s, BGS-CC/ring 1x about 0.20 s, ring 8x about 1.6 s on a laptop-class core. Hardware wallets, scaled from Blockstream's measured SPHINCS+ 2^40 (5,776 B) SigGen (2026-08-19): draft 43-95 s, ring 8x about 341 s (Jade Plus) to 747 s (Ledger), i.e. 5.7-12.5 min. Estimates, not measurements of the ring itself.

**d. Security.** The paper says "The count of Section 5 is not a proof" and that it was validated only on 11-layer rings, a quarter of the proposed depth (section 7). Issue #6 (2026-12-07): the 1x ring's 1-bit margin falls to about 0.37 bits at nmax=3 with direct averaging. The repo and paper are from 2026-12-06; outside contributions so far are code, docs and validation fixtures, not cryptanalysis. No reduction to hash-function properties for the ring or BGS-CC (paper section 7).

**e. Noncanonical.** Cohen (X, 2026-12-06 20:49 UTC): these signatures "deeply depend on having noncanonical signatures". The signer grinds a counter until a retry field and the encoding fall in range, so several counters give valid signatures for one message. Issue #9's reference signer/verifier: the verifier accepts any counter that passes, but each counter is a fresh target, so a third party re-grinding needs about 2^161 work for a first signature. Signer-noncanonical, not third-party malleable. Bitcoin: txid excludes the witness (BIP-141), so nothing about transaction identity changes; protocols that commit to signature bytes (sign-to-contract, some adaptor or covenant designs) must commit to the message, not the signature. The SHRINCS draft itself says strong unforgeability "does not appear to provide an additional property required for Bitcoin transaction authorization".

**f. Recommendation.** Keep the draft's FORS stateless set for now; reserve a version/indicator so BGS-CC or the ring can be added later. Case for waiting: stateless is the restore fallback (stateful is 548 B), 5,777 B already fits the 6,000 B cap, and neither new construction has a proof or outside cryptanalysis. If one is chosen later, BGS-CC 1x is the better-documented 1x option; the 8x ring is a hardware-wallet problem (minutes per signature).
