# Instances

One card per construction, in the order of Section 3 and Table 1 of the
paper. Every card has the same fields. Page numbers are PDF pages for
ePrint copies and printed pages for proceedings and journals.

Contents

- Full cancellation inside the authors' model:
  [W1 Wariki et al.](#w1-wariki-et-al-ieice-2026-revocable-id-ake-pi_gc),
  [W2 GBN10](#w2-gorantla-boyd-gonzalez-nieto-acisp-2010-ab-ake-gbn10),
  [W3 Alawatugoda](#w3-alawatugoda-eprint-2016032-leakage-resilient-ake-pi_1)
- Full cancellation, model unstated or excluded by the proof:
  [T1 TriQ-KEX](#t1-triq-kex-ngcc-kex-09-reference-code),
  [T2 FSXY12](#t2-fujioka-suzuki-xagawa-yoneyama-pkc-2012-gc-and-id-gc)
- Constructions that exclude the trigger:
  [X1 BCNP08](#x1-boyd-cliff-gonzalez-nieto-paterson-acisp-2008-protocol-1-bcnp08),
  [X2 GBNM09](#x2-gorantla-boyd-gonzalez-nieto-manulis-icisc-2009-gke-gbnm09),
  [X3 Lippold and Gonzalez Nieto](#x3-lippold-gonzalez-nieto-aisc-2010-certificateless-ka)
- Partial cancellation (the key stays secret):
  [P1-P4](#partial-cancellation)

---

## Full cancellation inside the authors' model

### W1 Wariki et al., IEICE 2026, revocable ID-AKE Pi_GC

- **Paper:** Section 3.1
- **Session key:** SK = G(ST,K'_A) xor G(ST,K'_B) xor G(ST,K'_tau),
  SKGen step 7, printed p.8
- **Attack:** a self-session with peer ID_A; the adversary returns C_A as
  C_B and supplies its own C_tau. Then K_B = K_A, the first two terms
  cancel, and SK = G(ST, KDF(s,K_tau)) is computed from public and chosen
  values.
- **Why the model allows it:** Send works for any identities and the
  adversary controls all communication (rid-eCK, printed pp.4-5); every
  freshness condition needs a reveal query and none is issued (Def. 1);
  Section 6 treats ID_A = ID_B as covered (printed p.12); proof hybrid H_2
  selects U_A, U_B with factor 1/(n_u^2 n_s n_T) (printed p.15).
- **Status:** the authors have confirmed the attack on their generic
  construction.

### W2 Gorantla, Boyd, Gonzalez Nieto, ACISP 2010, AB-AKE (GBN10)

- **Paper:** Section 3.2
- **Session key:** kappa = f_K1(sid) xor ... xor f_Kn(sid), Fig. 1 p.12
- **Attack:** return to U_i its own broadcast as the only other message:
  kappa = f_Ki(C_i||C_i) xor f_Ki(C_i||C_i) = 0.
- **Why the model allows it:** the adversary may "insert, delete or
  modify" messages (pp.10-11); Games 1 and 4, App. C pp.20-21.

### W3 Alawatugoda, ePrint 2016/032, leakage-resilient AKE pi_1

- **Paper:** Section 3.3
- **Session key:** K = PRF(r_A, A||C_A||B||C_B) xor PRF(r_B,
  A||C_A||B||C_B), Sec. 4.2 and Table 4, pp.22-23
- **Attack:** session Pi^s_{A,A}; deliver C_A back as C_B. Then r_B = r_A
  and K = 0^k, with no Corrupt, reveal or leakage query.
- **Why the model allows it:** sessions run "with intended partner
  principal V" (p.13), with no V != U clause; the adversary "controls all
  interaction and communication between parties" (p.18); unpartnered
  freshness, Def. 4.2 cond. 3 (pp.19-20); the proof's Game 2 picks "two
  distinct random principals" (App. A p.37).

---

## Full cancellation, model unstated or excluded by the proof

### T1 TriQ-KEX, NGCC kex-09, reference code

- **Paper:** Section 3.4 and Appendix A (Table 4)
- **Session key:** FSXY12 shape over TriQ-KEM, specification Sec. III-G p.8;
  the reference code computes the three terms with one label and one
  transcript (KEX_AlgorithmInstance.c, lines 282-291 at ngcc-harness commit
  6dc67354)
- **Attack:** reflected self-session; SK = G_{KDF(s,K_T)}(ST).
- **Result:** predicted in 8 of 8 self-sessions, 0 of 8 controls.
  Reproduce it: [reproduce/triq](../reproduce/triq/).
- **Status:** model unstated; reported as
  [ngcc-harness#78](https://github.com/ngcc-dev/ngcc-harness/issues/78),
  accepted on ngcc.dev as [kex-09-6](https://ngcc.dev/reports/kex-09.html#kex-09-6-a-reflected-initiator-ciphertext-cancels-two-session-key-terms-when-the-peer-key-is-the-initiators-own),
  severity High.
- **Related:** Saarinen and Ding record an earlier finding on the same
  role labels, kex-09-3, a copied-key unknown-key-share when two
  identities certify one public key. The reflected self-session needs no
  second identity, and the adversary learns the session key.

### T2 Fujioka, Suzuki, Xagawa, Yoneyama, PKC 2012, GC and ID-GC

- **Paper:** Section 3.5
- **Session key:** SK = G_K'1(ST) xor G_K'2(ST) xor G_K'3(ST), ePrint
  2012/211 p.11 (GC), pp.16-17 (ID-GC)
- **Result:** SK = G_K'3(ST)
- **Status:** the text admits a self-session (p.6; id-CK+ unchanged, p.7);
  the proof excludes it ("all N users' ... except U_B", p.23).

---

## Constructions that exclude the trigger

These are not breaks: the authors' model rules out the trigger. Paper:
Section 3.6.

### X1 Boyd, Cliff, Gonzalez Nieto, Paterson, ACISP 2008, Protocol 1 (BCNP08)

- **Session key:** K_A = Expd_K''_A(s) xor Expd_K''_B(s),
  s = A||C_A||B||C_B, ePrint 2008/007 p.9
- **Model clause:** "Pj is another party" (p.5); keys generated per party.
  Swanson's thesis (printed p.34) records the convention: "Reflection
  attacks are also ignored, since parties cannot be both the owner and
  peer of a session."

### X2 Gorantla, Boyd, Gonzalez Nieto, Manulis, ICISC 2009, GKE (GBNM09)

- **Session key:** kappa from Encap({pk_j : j != i}), Fig. 2 p.7
- **Model clause:** keys generated per party (p.3)

### X3 Lippold, Gonzalez Nieto, AISC 2010, certificateless KA

- **Session key:** BCNP08 Protocols 1 and 2, Tables 1-2, printed p.80
- **Result:** K_A = 0 in Protocol 1; in Protocol 2 only a term the
  adversary can compute remains
- **Model clause:** "a party will not run a session with itself"
  (printed p.77)

---

## Partial cancellation

Two terms cancel but at least one secret term remains. Paper: Section 3.7.

| ID | Construction | Session key | What survives |
|---|---|---|---|
| P1 | Yoneyama, IPSJ JIP 24(1) 2016 | four G terms, printed p.17 | G_K3 xor G_K4 |
| P2 | Bergsma, Jager, Schwenk, PKC 2015 / ePrint 2015/015 | k = k_nike,nike xor k_nike,tmp xor k_tmp,nike xor k_tmp,tmp, p.13 | two mixed terms cancel; static and ephemeral self-terms remain |
| P3 | Yoneyama, SECRYPT 2013, hierarchical ID-AKE | SK = F(ST,sigma_1) xor F(ST,sigma_2) xor F(ST,sigma_3), printed p.522 | sigma_3 term |
| P4 | Fathirad, Devlin, Sci. World J. 2015 | K = f_K1(sid) xor ... xor f_Kn(sid), p.3 | unsigned-round-2 variant: a duplicated broadcast cancels two terms, the victim's own term remains; no formal model |
