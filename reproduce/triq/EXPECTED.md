# Expected output

Table 4 of the paper (Appendix A). First 8 bytes of each session key.
Recorded with GCC 13.3 on x86-64 Ubuntu 24.04, ngcc-harness at
`6dc67354de07ea9ae22dbbc641d95233f2b77faa`; the full run takes about
10 seconds. The runs are deterministic, so the same values should appear
on any platform.

- **Self** rows: the victim talks to itself, the attacker reflects its
  ciphertext, and its prediction equals the session key (`match=1`).
- **Control** rows: the same reflection against a different peer; the
  prediction fails (`match=0`).

| Level | Seed | Peer | Victim SK | Adversary prediction | Match |
|---|---|---|---|---|---|
| 128 | 0 | self | `06fac1dbce328eae` | `06fac1dbce328eae` | 1 |
| 128 | 0 | control | `9304d284b74de054` | `25266ec86db3df76` | 0 |
| 128 | 1 | self | `21b295fcbb3c04f8` | `21b295fcbb3c04f8` | 1 |
| 128 | 1 | control | `4c1e8d3d6d07722c` | `3370208f83f0ff0d` | 0 |
| 256 | 0 | self | `9f54c92552c763c6` | `9f54c92552c763c6` | 1 |
| 256 | 0 | control | `a1aa8442387a5187` | `fdda196a60166209` | 0 |
| 256 | 1 | self | `a74f250289fef09e` | `a74f250289fef09e` | 1 |
| 256 | 1 | control | `a60e27323dc6f706` | `fe4ce5c994abd56f` | 0 |
| 384 | 0 | self | `5a818ba4a8ed7355` | `5a818ba4a8ed7355` | 1 |
| 384 | 0 | control | `e54071a0cd20e0fb` | `810ca4d065fdfc61` | 0 |
| 384 | 1 | self | `cc2400713a8be624` | `cc2400713a8be624` | 1 |
| 384 | 1 | control | `4892acfd546270d4` | `0a14c4c2ab11332f` | 0 |
| 512 | 0 | self | `5d0af3d319de7fa8` | `5d0af3d319de7fa8` | 1 |
| 512 | 0 | control | `e663c72f3a146cb7` | `b1e07a874cf0fd26` | 0 |
| 512 | 1 | self | `57bf8534787a1523` | `57bf8534787a1523` | 1 |
| 512 | 1 | control | `b9ae380a0fc21441` | `8209d13ef51a65a1` | 0 |
