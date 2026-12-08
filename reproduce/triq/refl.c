/* refl.c: TriQ-KEX reflected self-session against the unmodified wrapper.
 * Victim A initiates with peer key = its own key. The attacker reflects CT_A
 * into the CT_B slot of M2 and supplies CT_T, which it encapsulates itself to
 * A's ephemeral key ek_T (so it knows K_T). It then predicts A's session key
 * from public data and K_T only: SK = G(KDF(s, K_T), ST).
 * Control: the same reflection when A's peer is B (pk_B != pk_A). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "KEX_AlgorithmInstance.h"
#include "api.h"
#include "parameters.h"
#include "auxfunc.h"
#include "drng.h"
#include KDF_S_H /* the public kdf_s constant, copied from KEX_AlgorithmInstance.c */

DRNG_ctx drng_algorithm;
#define PK CRYPTO_PUBLICKEYBYTES
#define CT CRYPTO_CIPHERTEXTBYTES
#define SS CRYPTO_BYTES

static void cat(unsigned char **p, const void *x, size_t n) { memcpy(*p, x, n); *p += n; }

/* attacker model: built from the specification, uses only pseudoXOF */
static void predict(unsigned char *out, const unsigned char *pka, const unsigned char *pkb,
                    const unsigned char *ct_a, const unsigned char *pk_t,
                    const unsigned char *ct_b, const unsigned char *ct_t, const unsigned char *k_t)
{
    unsigned char k3[SEED_BYTES], in1[13 + SEED_BYTES + SS], *p = in1;
    size_t n = 11 + SEED_BYTES + 12 + 8 + 3 * PK + 3 * CT;
    unsigned char *in2 = malloc(n), *q = in2;
    cat(&p, "TriQ-FSXY-KDF", 13); cat(&p, kdf_s, SEED_BYTES); cat(&p, k_t, SS);
    pseudoXOF(8ULL * SEED_BYTES, in1, 8ULL * sizeof in1, k3);
    cat(&q, "TriQ-FSXY-G", 11); cat(&q, k3, SEED_BYTES);
    cat(&q, "TriQ-FSXY-ST", 12); cat(&q, "ID_AID_B", 8);
    cat(&q, pka, PK); cat(&q, pkb, PK); cat(&q, ct_a, CT); cat(&q, pk_t, PK); cat(&q, ct_b, CT); cat(&q, ct_t, CT);
    pseudoXOF(8ULL * SS, in2, 8ULL * n, out);
    free(in2);
}

int main(void)
{
    static unsigned char pkA[PK], skA[1 << 17], pkB[PK], skB[1 << 17], sta[1 << 18], m1[1 << 18],
                         m2[1 << 18], ct_t[CT], k_t[SS], ssA[SS], pred[SS], seed[48];
    unsigned long long a, b, c, stal, m1l, ssl, skl = kex_get_sk_len_bytes(), m2l = 8 + 2ULL * CT;
    int fail = 0;
    for (int s = 0; s < 2; s++) {
        for (int i = 0; i < 48; i++) seed[i] = (unsigned char)(13 * s + i);
        init_random_number(&drng_algorithm, seed, 48);
        kex_init_a(pkA, &a, skA, &b, sta, &c);
        kex_init_b(pkB, &a, skB, &b, sta, &c);
        for (int ctl = 0; ctl < 2; ctl++) {
            unsigned char *peer = ctl ? pkB : pkA;
            int r1 = kex_generate_pass1_msg_a(skA, skl, peer, PK, sta, &stal, m1, &m1l);
            const unsigned char *ct_a = m1 + 8, *pk_t = m1 + 8 + CT;
            crypto_kem_enc(ct_t, k_t, pk_t);                     /* attacker -> ek_T */
            memcpy(m2, "ID_AID_B", 8); memcpy(m2 + 8, ct_a, CT); /* CT_B := CT_A */
            memcpy(m2 + 8 + CT, ct_t, CT);
            int r2 = kex_derive_ss_a(skA, skl, peer, PK, m2, m2l, sta, stal, ssA, &ssl);
            predict(pred, pkA, peer, ct_a, pk_t, ct_a, ct_t, k_t);
            int eq = memcmp(ssA, pred, SS) == 0;
            printf("TriQ-KEX-%d seed=%d %-12s pass1=%d derive_a=%d SK_A=", PARAM_SECURITY_BYTES * 8, s,
                   ctl ? "peer=B(ctl)" : "peer=A", r1, r2);
            for (int i = 0; i < 8; i++) printf("%02x", ssA[i]);
            printf(" attacker=");
            for (int i = 0; i < 8; i++) printf("%02x", pred[i]);
            printf(" match=%d\n", eq);
            fail |= (r1 | r2) != 0 || eq != !ctl;
        }
    }
    return fail;
}
