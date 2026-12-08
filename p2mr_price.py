#!/usr/bin/env python3
"""P2MR (BIP-360) 1-in 2-out spend through a single SHRINCS leaf (CHECKSIGMUX 0xC2 conventions),
for the SHRINCS draft stateless signature, BGS-CC 1x, ring 1x and ring 8x (Bram Cohen).
Serialization: stripped tx 137 B (4 version + 1 vin-count + 36 outpoint + 1 scriptSig-len + 4 sequence
+ 1 vout-count + 2 x (8 value + 1 len + 34 P2MR/P2TR scriptPubKey) + 4 locktime); segwit marker/flag 2 WU;
witness = count + [signature element, leaf script, control block], each with a compactsize length prefix.
Signature element = SHRINCS signature (incl. 1-byte indicator) + 1 mandatory hash_type byte (0xC2).
Leaf script = <0x01 flag || 48-byte SHRINCS pk> OP_CHECKSIG = 1 + 49 + 1 = 51 B.
Control block = 1 + 32 x depth; depth 1 (2-leaf tree), depth 3 (8-leaf balanced tree)."""
import math
def cs(n): return 1 if n < 253 else (3 if n <= 0xffff else 5)
STRIPPED_WU = 4 * 137
def spend(sig, depth):
    items = [sig + 1, 51, 1 + 32 * depth]
    wit = cs(len(items)) + sum(cs(i) + i for i in items)
    return STRIPPED_WU + 2 + wit
p2tr = STRIPPED_WU + 2 + 1 + 1 + 64
sets = [("SHRINCS draft stateless", 5777), ("BGS-CC 1x", 3605), ("Ring 1x", 3429), ("Ring 8x", 2561)]
print(f"P2TR key-path 1-in 2-out: {p2tr} WU = {math.ceil(p2tr/4)} vB; {4_000_000//p2tr} spends per 4 MWU block")
print(f"{'set':26} {'sig B':>6} {'tree':7} {'WU':>6} {'vB':>6} {'x P2TR':>7} {'spends/4MWU':>11} {'% P2TR cap':>10} {'sig elem':>8} {'<=6000 B':>8} {'headroom':>8} {'fee 2':>7} {'fee 10':>7} {'fee 50':>7}")
for depth, tree in [(1, "2-leaf"), (3, "8-leaf")]:
    for name, sig in sets:
        w = spend(sig, depth); vb = math.ceil(w / 4)
        el = sig + 1
        print(f"{name:26} {sig:6} {tree:7} {w:6} {vb:6} {w/p2tr:7.2f} {4_000_000//w:11} {100*p2tr/w:10.2f} {el:8} {str(el<=6000):>8} {6000-el:8} {2*vb:7,} {10*vb:7,} {50*vb:7,}")
