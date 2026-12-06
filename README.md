# Reflection attacks on XOR-of-PRF session-key combiners

Artifact for the paper "A Convention Doing Cryptographic Work: XOR-of-PRF
Session-Key Combiners off the Diagonal" by Bhabani Sankar Das
(Cryptology ePrint Archive, Paper 2026/XXXX).

Many key-exchange protocols derive the session key as an XOR of one PRF
evaluated on the transcript under each component key:

    SK = F(K1, x) xor F(K2, x) [xor ...]

The security arguments for this combiner need the component keys to be
independent. In the original models that independence comes from a
convention (a party never runs a session with itself). Once an adversary
can make two component keys equal, for example by reflecting a party's own
ciphertext back to it, the two terms cancel and the session key collapses
to a value the adversary knows.

## Results

| Construction | Trigger | Inside the authors' model | Result |
|---|---|---|---|
| Wariki et al., IEICE 2026, revocable ID-AKE (Pi_GC) | reflected self-session | yes | SK = G(ST, KDF(s, K_tau)) |
| Gorantla, Boyd, Gonzalez Nieto, ACISP 2010, AB-AKE | echo of own broadcast | yes | kappa = 0 |
| Alawatugoda, ePrint 2016/032, leakage-resilient AKE (pi1) | reflected self-session | yes | K = 0 |
| TriQ-KEX, NGCC kex-09 (reference code) | reflected self-session | model unstated | session key predicted, 8 of 8 |
| FSXY12 generic construction and ID-GC | reflected self-session | text admits, proof excludes | SK = G(K'_3, ST) |
| Boyd et al. 2008 Protocol 1; Gorantla et al. 2009 GKE; Lippold and Gonzalez Nieto 2010 | self-session or shared key | no (excluded by the model) | key 0 or terms cancel |
| Yoneyama, JIP 2016; Bergsma, Jager, Schwenk 2015; Yoneyama 2013; Fathirad and Devlin 2015 | reflection or duplicated broadcast | varies | partial: the key stays secret |

43 further entries (constructions, code bases and standards) were checked
and found immune: [data/immune.md](data/immune.md). Every instance with its
formula and page reference: [data/instances.md](data/instances.md).

No deployed code or standard was found to be affected. The TriQ-KEX result
was reported on the ngcc.dev tracker and accepted as kex-09-6.

## Reproduce the TriQ-KEX result

Requires a C compiler and a checkout of
[ngcc-dev/ngcc-harness](https://github.com/ngcc-dev/ngcc-harness) at
commit `6dc67354de07ea9ae22dbbc641d95233f2b77faa`.

    git clone https://github.com/ngcc-dev/ngcc-harness
    git -C ngcc-harness checkout 6dc67354de07ea9ae22dbbc641d95233f2b77faa
    cd triq && sh build.sh ../ngcc-harness

The program links the unmodified TriQ-KEX reference wrapper and uses only
the public KEX API, the public KEM encapsulation and the submission's
pseudoXOF. For each of the four security levels and two seeds it prints a
self-session row (`match=1`: the adversary's prediction equals the victim's
session key) and a control row against a distinct peer (`match=0`). Exit
status 0 means the expected pattern held. The values from the paper are in
[triq/expected_keys.md](triq/expected_keys.md).

## Further files

- [METHODOLOGY.md](METHODOLOGY.md): search channels, counts, and the
  sources that could not be checked.
- [AI_DISCLOSURE.md](AI_DISCLOSURE.md)
- [CITATION.cff](CITATION.cff)

## License

Code: MIT. Data and text: CC BY 4.0.
