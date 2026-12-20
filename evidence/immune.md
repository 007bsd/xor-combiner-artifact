# Entries checked and found immune

Appendix B of the paper (grouped by reason in Table 2). Every entry was
read in full text. The reason column says why the cancellation cannot
happen: usually the session key is a hash or KDF over all the component
keys, or the XORed terms come from keys an adversary cannot make equal.

| # | Entry and source | Reason |
|---|---|---|
| 1 | Wariki et al. ΠDC , printed p. 10 | hash, SK = H2(·) |
| 2 | Birkett, Stebila, ACISP 2010, ePrint 2010/082 | single signed-DH secret |
| 3 | Steinwandt, Suárez Corona, ePrint 2010/235 | hash of all ki |
| 4 | Fujioka, Takashima, Yoneyama, ProvSec 2019, ePrint 2018/1033 | hash |
| 5 | Katzenpost `hpqc` v0.0.96, `split_prf.go` | distinct KEMs |
| 6 | `pqc_kyber` 0.7.1 (crates.io), `kex.rs` | hash |
| 7 | CIRCL v1.6.1 hybrid KEM, `hybrid.go` | hash |
| 8 | QuantumGate, `PeerKeys.h` | hash with shared global secret |
| 9 | `dcrypt-hybrid` 4.0.1 (crates.io) | hash |
| 10--13 | PQ group-AKE repositories `jiep/pq-gake-fsxy`, `lin-1214/pq_communication`, `jiep/kyber-gake`, `patrikkaprinay/pq-gake` | XOR only as group mask; key hashed |
| 14--22 | `jiep/generic-anon-ake`, `etclab/abke`, `clatterjs`, `saorsa-pqc`, `q-periapt-core`, `tectonic-bedrock`, `pq-kem-combiner`, three Go hybrid-KEM modules (one entry), `TetraCryptPGC` | no XOR key combiner |
| 23 | KpqC: LAC.AKE, SMAUG-T, NTRU+, PALOMA, REDOG, TiGER, IPCC, Layered ROLLO-I | LAC.AKE hashes; others are plain KEMs |
| 24 | CACR key-exchange track: SIAKE, SKCN-MLWE, LAC.KEX | hash or KDF over transcript |
| 25 | NIST PQC round-1 AKEs: LAC, OKCN/AKCN/CNKE, Kyber.AKE | hash or KDF |
| 26 | IETF/CFRG drafts: `cfrg-hybrid-kems`, `ounsworth-cfrg-kem-combiners`, `lamps-pq-composite-kem`, `openpgp-pqc`, `tls-hybrid-design`, `sshm-mlkem-hybrid-kex`, `ipsecme-ikev2-multiple-ke`, `mls-combiner`, `hpke-pq`, `celi-wiggers-tls-authkem`, `whyte-qsh-tls13` | hash or KDF over concatenation |
| 27 | ETSI TS 103 744 V1.1.1 and V1.2.2 | CatKDF / CasKDF |
| 28 | ETSI TS 104 015 (Covercrypt) | per-recipient mask, no equal-able terms |
| 29 | NIST SP 800-227 and the SP 800-133 XOR option | hash; XOR only of distinct KEMs |
| 30 | NGCC key-exchange candidates kex-01 to kex-08 | no XOR-of-PRF combiner with a reachable diagonal |
| 31 | Tian, Yang, Mu, Liang, Yu, ProvSec 2016 | single multilinear-map product |
| 32 | Fujioka et al., id-eCK ID-AKE, IEICE E96-A(6) 2013 (Πsym, Πasym; Πsym reprints Fujioka-Suzuki-Ustaoglu Pairing 2010 Π2) | hash |
| 33 | Fujioka, Suzuki, Xagawa, Yoneyama, ASIACCS 2013 (FSXY13) | hash |
| 34 | González Vasco, Pérez del Pozo, Suárez Corona, IET Inf. Sec. 2018 | XOR only as group mask; key from a PRF of a hash |
| 35 | Yang, ePrint 2013/365 (GC-KKN) | same combiner; NIKE outputs ⊥ for equal identities (p. 9) |
| 36 | Alawatugoda, ePrint 2015/1248; Alawatugoda-Okamoto, ePrint 2021/861; Chakraborty-Paul-Pandu Rangan, ePrint 2017/451 | static and ephemeral DH terms, unequal under reflection |
| 37 | Ishibashi, Yoneyama, ePrint 2022/616 and IPSJ JIP 32 (2024) | terms from different keys, not equal-able |
| 38 | Yoneyama, Yoshida, Kawahara, Kobayashi, ePrint 2016/833 | terms from different sources |
| 39 | Lyu, Liu, PKC 2024, ePrint 2023/706 | tagged KEM binds the identity; equality needs a KEM that ignores its tag |
| 40 | Alawatugoda, Stebila, Boyd, ePrint 2014/131, 2014/264, 2015/335 | KDF over concatenation |
| 41 | ePrint 2009/423, 2010/083, 2010/494, 2011/050, 2011/688, 2012/381, 2013/393, 2013/871, 2014/661, 2014/1001, 2015/328, 2016/354, 2016/388, 2016/1166, 2017/418, 2017/853, 2018/361, 2018/817, 2020/1282, 2021/887, 2023/167, 2023/1761, 2024/1865, 2024/1994, 2025/301, 2025/1005, 2025/1755 | single PRF, hash or KDF; 2018/817 uses distinct PRFs |
| 42 | ePrint 2008/295, 2009/115, 2010/225, 2026/445; Escribano Pablos et al., IEEE Access 2022 | XOR only as a mask |
| 43 | ePrint 2012/504, 2021/740, 2026/249, 2026/1761; Boyd-González Nieto, IMACC 2011; Xie-Yan-Shu, IJSIA 2015, and its 2018 version; IPSJ JIP 34 (2026) 557 | no combiner, or hash over concatenation |
