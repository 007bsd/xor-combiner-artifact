# When Two Keys Become One: Reflection Attacks on XOR-Combined Key Exchange

Code and evidence for the paper by Bhabani Sankar Das,
[Cryptology ePrint Archive, Paper 2026/3394](https://eprint.iacr.org/2026/3394).

**In one paragraph.** Many key-exchange protocols derive the session key
as an XOR of one PRF evaluated on the transcript under each component key,
`SK = F(K1, x) xor F(K2, x) [xor ...]`. The security arguments need the
component keys to be independent, and the original models get that from a
convention: a party never runs a session with itself or receives its own
message as another party's. If an adversary can
make two component keys equal, for example by reflecting a party's own
ciphertext back to it, the two terms cancel and the session key collapses
to a value the adversary knows. The paper breaks three published key
exchange protocols with security proofs inside their own security models,
reproduces the attack on the TriQ-KEX reference code, defines the missing
property, security on the diagonal, and proves that a label per term
achieves it.

## Results at a glance

Each ID links to its evidence card: the quoted formula, the attack and the
model clauses, with page numbers.

| ID | Construction | Trigger in model | Result | How to check |
|---|---|---|---|---|
| [W1](evidence/instances.md#w1-wariki-et-al-ieice-2026-revocable-id-ake-pi_gc) | Wariki et al., IEICE 2026, revocable ID-AKE | yes | key computable by the adversary; attack confirmed by the authors | read card, paper Sec. 3.1 |
| [W2](evidence/instances.md#w2-gorantla-boyd-gonzalez-nieto-acisp-2010-ab-ake-gbn10) | Gorantla, Boyd, Gonzalez Nieto, ACISP 2010 | yes | key = 0 | read card, paper Sec. 3.2 |
| [W3](evidence/instances.md#w3-alawatugoda-eprint-2016032-leakage-resilient-ake-pi_1) | Alawatugoda, ePrint 2016/032 | yes | key = 0 | read card, paper Sec. 3.3 |
| [T1](evidence/instances.md#t1-triq-kex-ngcc-kex-09-reference-code) | TriQ-KEX, NGCC kex-09 (reference code) | unstated | key predicted in 8 of 8 runs | **run it**, see below |
| [T2](evidence/instances.md#t2-fujioka-suzuki-xagawa-yoneyama-pkc-2012-gc-and-id-gc) | FSXY12 generic construction and ID-GC | text admits, proof excludes | key computable | read card, paper Sec. 3.5 |
| [X1-X3](evidence/instances.md#constructions-that-exclude-the-trigger) | BCNP08, GBNM09, Lippold and Gonzalez Nieto | no | not a break | read cards, paper Sec. 3.6 |
| [P1-P4](evidence/instances.md#partial-cancellation) | Yoneyama 2016 and 2013, Bergsma et al. 2015, Fathirad and Devlin 2015 | varies | partial: the key stays secret | read table, paper Sec. 3.7 |
| [43 entries](evidence/immune.md) | constructions, code bases and standards | | immune | read list, paper Sec. 4 |

None of the 43 further entries we checked (published constructions, public
code bases and standards) is affected; the search method is in
[evidence/method.md](evidence/method.md). For the TriQ-KEX report and the
authors' confirmation, see [Disclosure](#disclosure).

## Countermeasures

The paper does not prescribe one fix. Section 2 and the Discussion name
these routes:

- **A label per term**, G(<x, i>, K_i) with an injective encoding of the
  transcript x and the index i. Proposition 1 proves this combiner secure
  on the diagonal from PRF security alone.
- **One hash over all keys and the transcript**, SK = H(K_1, ..., K_n, x),
  secure on the diagonal when H is modelled as a random oracle. The
  direct construction of Wariki et al. and most entries in the
  [immune list](evidence/immune.md) do this.
- **One extra term the adversary can neither learn nor cancel**, as in
  Yoneyama's four-term variant (P1).

Rejecting a ciphertext equal to one's own outgoing ciphertext is narrower:
it blocks only the reflected self-session. With any of them, a key-exchange proof
still has to show that the challenge transcript is fresh. The paper does
not re-prove the affected constructions with any of these fixes.

## About TriQ-KEX

TriQ-KEX (Luo, Guan, Zhao, Wang, Hou and Yu) is candidate kex-09 in round 1
of China's Next Generation Commercial Cryptographic (NGCC) algorithms
program, a new public competition for commercial cryptographic algorithms.
It instantiates the FSXY12 construction with the submitters' code-based
TriQ-KEM, and its specification derives the session key as
SK = G_K'A(ST) xor G_K'B(ST) xor G_K'T(ST) (Sec. III-G, p. 8). The
reference code computes the three terms with one label and one transcript.
The specification defines U_A and U_B as role labels and neither excludes
nor rejects a peer key equal to the caller's own, so a reflected
self-session makes K'A = K'B. The round-1 submissions are public in
[ngcc-dev/ngcc-harness](https://github.com/ngcc-dev/ngcc-harness), and
public analysis of them is recorded on [ngcc.dev](https://ngcc.dev/),
including an earlier finding on the same role labels, kex-09-3 (a copied-key
unknown-key-share).

## Disclosure

The TriQ-KEX result was reported on the ngcc.dev tracker as
[ngcc-harness#78](https://github.com/ngcc-dev/ngcc-harness/issues/78) and
accepted as [kex-09-6](https://ngcc.dev/reports/kex-09.html#kex-09-6-a-reflected-initiator-ciphertext-cancels-two-session-key-terms-when-the-peer-key-is-the-initiators-own)
with severity High. The authors of Wariki et al.
(IEICE 2026) were informed by email on 6 December 2026; on 10 December
2026 they confirmed that the observation on their generic construction is
correct, and they are arranging a correction with the IEICE editorial
office.

## What the attacker sees

The whole adversary is one function, `predict()` in
[reproduce/triq/refl.c](reproduce/triq/refl.c). Its argument list is the
proof of the claim: the two public keys, the ciphertexts on the wire, the
victim's ephemeral public key, and K_T, the key the adversary encapsulated
itself. Nothing secret of the victim's goes in. The program computes the
victim's session key separately and only compares the two afterwards,
which is the `match` column.

Nothing of TriQ-KEX is copied here: `build.sh` fetches the submission from
ngcc-harness at a pinned commit. The material analysed is public: the
papers, and the round-1 submissions NGCC published for public analysis.

## Reproduce the TriQ-KEX result (about 10 seconds)

Needs a C compiler (tested: GCC 13.3, x86-64, Ubuntu 24.04). From the
root of this repository:

    git clone https://github.com/ngcc-dev/ngcc-harness
    git -C ngcc-harness checkout 6dc67354de07ea9ae22dbbc641d95233f2b77faa
    sh reproduce/triq/build.sh ngcc-harness

It builds the unmodified TriQ-KEX reference code for all four security
levels and runs two seeds each. Every **self** row should print `match=1`
(the adversary's prediction equals the victim's session key) and every
**control** row `match=0`. Exit status 0 means the pattern held. The
expected values are in [reproduce/triq/EXPECTED.md](reproduce/triq/EXPECTED.md).

The program uses only the public KEX API, the public KEM encapsulation and
the submission's own pseudoXOF; see the comment at the top of
[refl.c](reproduce/triq/refl.c).

## What is where

| Paper | File |
|---|---|
| Table 1 and Section 3 (instances) | [evidence/instances.md](evidence/instances.md) |
| Table 2, Section 4 and Appendix B (immune) | [evidence/immune.md](evidence/immune.md) |
| Section 6 (method, unchecked sources) | [evidence/method.md](evidence/method.md) |
| Table 4 and Appendix A (TriQ-KEX runs) | [reproduce/triq/](reproduce/triq/) |

```
README.md               start here
evidence/               what was read: one card per instance, the immune list, the method
reproduce/triq/         what can be run: refl.c, build.sh, EXPECTED.md
LICENSE                 MIT for code, CC BY 4.0 for data and text
```

## Citation

The full write-up is published as
[Cryptology ePrint Archive, Paper 2026/3394](https://eprint.iacr.org/2026/3394).

```bibtex
@misc{cryptoeprint:2026/3394,
      author = {Bhabani Sankar Das},
      title = {When Two Keys Become One: Reflection Attacks on {XOR}-Combined Key Exchange},
      howpublished = {Cryptology {ePrint} Archive, Paper 2026/3394},
      year = {2026},
      url = {https://eprint.iacr.org/2026/3394}
}
```

## AI disclosure

This work was carried out with AI assistance (Anthropic's Claude) under
the author's direction: literature and code searches, analysis of the
constructions, the reproduction code, and drafting of the text. The author
reviewed the results and takes responsibility for all claims.

## License

Code: MIT. Data and text: CC BY 4.0.
