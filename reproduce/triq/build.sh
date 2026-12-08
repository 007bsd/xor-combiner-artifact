#!/bin/sh
# Build and run the TriQ-KEX reflection check for all four security levels.
# usage: sh reproduce/triq/build.sh <path to ngcc-harness checkout>
# Exit status 0: every self-session matched and every control did not.
[ -d "$1/kex-09" ] || { echo "usage: sh build.sh <ngcc-harness checkout>" >&2; exit 2; }
H=$(cd "$1" && pwd); cd "$(dirname "$0")" || exit 2
R=$H/kex-09/TriQ-KEX/Implementations/Reference_Implementation; out=0
for L in 128 256 384 512; do
  T=$R/TriQ-KEX-$L; V=$T/src/ref
  sed -n '/static const unsigned char kdf_s/,/};/p' $T/KEX_AlgorithmInstance.c > kdf_s_$L.h
  cc -std=gnu99 -O2 -w -DKDF_S_H="\"kdf_s_$L.h\"" -I. -I$T -I$T/src/common -I$T/src/common/triq-$L -I$V -I$V/triq-$L -o refl_$L refl.c $T/KEX_AlgorithmInstance.c $T/drng.c $T/auxfunc.c $T/src/common/code.c $T/src/common/crypto_memset.c $T/src/common/fft.c $T/src/common/kem.c $T/src/common/symmetric.c $V/gf.c $V/gf2x.c $V/triq_pke.c $V/parsing.c $V/reed_muller.c $V/reed_solomon.c $V/vector.c -lm || exit 1
  ./refl_$L || out=1
done
exit $out
