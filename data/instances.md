# Instances

Table 1 and Section 3 of the paper. Page numbers are PDF pages for ePrint
copies and printed pages for proceedings and journals.

## Full cancellation, inside the authors' model

| Construction | Session key | Attack | Model clauses |
|---|---|---|---|
| Wariki et al., IEICE 2026, revocable ID-AKE Pi_GC | SK = G(ST,K'_A) xor G(ST,K'_B) xor G(ST,K'_tau), SKGen step 7, printed p.8 | self-session with peer ID_A, adversary returns C_A and its own C_tau: K_B = K_A, SK = G(ST, KDF(s,K_tau)) from public and chosen values | Send for any identities, adversary controls all communication (rid-eCK, printed pp.4-5); every freshness condition needs a reveal query, none is issued (Def. 1); Section 6 treats ID_A = ID_B as covered (printed p.12); proof hybrid H_2 selects U_A, U_B with factor 1/(n_u^2 n_s n_T) (printed p.15) |
| Gorantla, Boyd, Gonzalez Nieto, ACISP 2010, AB-AKE (GBN10) | kappa = f_K1(sid) xor ... xor f_Kn(sid), Fig. 1 p.12 | return to U_i its own broadcast as the only other message: kappa = f_Ki(C_i||C_i) xor f_Ki(C_i||C_i) = 0 | adversary may "insert, delete or modify" messages (pp.10-11); Games 1 and 4, App. C pp.20-21 |
| Alawatugoda, ePrint 2016/032, leakage-resilient AKE pi_1 | K = PRF(r_A, A||C_A||B||C_B) xor PRF(r_B, A||C_A||B||C_B), Sec. 4.2 and Table 4, pp.22-23 | session Pi^s_{A,A}, deliver C_A back as C_B: r_B = r_A, K = 0^k; no Corrupt, reveal or leakage query | sessions "with intended partner principal V" (p.13), no V != U clause; adversary "controls all interaction and communication between parties" (p.18); unpartnered freshness, Def. 4.2 cond. 3 (pp.19-20); proof Game 2 picks "two distinct random principals" (App. A p.37) |

## Full cancellation, model unstated or excluded by the proof

| Construction | Session key | Result | Status |
|---|---|---|---|
| TriQ-KEX, NGCC kex-09, reference code | FSXY12 shape over TriQ-KEM, spec Sec. III-G p.8 | SK = G_{KDF(s,K_T)}(ST), predicted 8 of 8; control 0 of 8 | model unstated; ngcc.dev kex-09-6 |
| Fujioka, Suzuki, Xagawa, Yoneyama, PKC 2012 / ePrint 2012/211, GC and ID-GC | SK = G_K'1(ST) xor G_K'2(ST) xor G_K'3(ST), p.11 (GC), pp.16-17 (ID-GC) | SK = G_K'3(ST) | text admits a self-session (p.6; id-CK+ unchanged, p.7); proof excludes it ("all N users' ... except U_B", p.23) |

## Full cancellation, excluded by the model

| Construction | Session key | Model clause |
|---|---|---|
| Boyd, Cliff, Gonzalez Nieto, Paterson, ACISP 2008, Protocol 1 (BCNP08) | K_A = Expd_K''_A(s) xor Expd_K''_B(s), s = A||C_A||B||C_B, ePrint 2008/007 p.9 | "Pj is another party" (p.5) |
| Gorantla, Boyd, Gonzalez Nieto, Manulis, 2009, GKE (GBNM09) | kappa from Encap({pk_j : j != i}), Fig. 2 p.7 | keys generated per party (p.3) |
| Lippold, Gonzalez Nieto, AISC 2010, certificateless KA | BCNP08 Protocols 1 and 2, Tables 1-2, printed p.80 | "a party will not run a session with itself" (printed p.77) |

## Partial cancellation (the key stays secret)

| Construction | Session key | What survives |
|---|---|---|
| Yoneyama, IPSJ JIP 24(1) 2016 | four G terms, printed p.17 | G_K3 xor G_K4 |
| Bergsma, Jager, Schwenk, PKC 2015 / ePrint 2015/015 | k = k_nike,nike xor k_nike,tmp xor k_tmp,nike xor k_tmp,tmp, p.13 | two mixed terms cancel; static and ephemeral self-terms remain |
| Yoneyama, SECRYPT 2013, hierarchical ID-AKE | SK = F(ST,sigma_1) xor F(ST,sigma_2) xor F(ST,sigma_3), printed p.522 | sigma_3 term |
| Fathirad, Devlin, Sci. World J. 2015 | K = f_K1(sid) xor ... xor f_Kn(sid), p.3 | unsigned-round-2 variant: duplicated broadcast cancels two terms, the victim's own term remains; no formal model |
