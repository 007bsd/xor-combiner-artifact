# Method and limitations

Section 6 of the paper.

Every construction was read in full text. Formulas and model clauses are
quoted with the page number of the copy used (PDF page for ePrint copies,
printed page for proceedings). A source counted as checked only when its
full text was available; paywalled or blocked sources are listed below as
unchecked, never as clean.

A construction is an instance when (1) its session key is an XOR of one
PRF on one input under separate keys, and (2) an adversary without secret
keys can make two of those keys equal. Each item is classified as a full
cancellation inside the authors' model, a full cancellation that the
model excludes, a partial cancellation (the key stays secret), or immune.

## Search

- Citations of BCNP08, FSXY12, GBN10, GBNM09, Wariki et al. 2026 and
  Yoneyama 2016 through OpenAlex and Semantic Scholar.
- IACR ePrint: 47 metadata queries, 290 distinct hits triaged by title,
  38 papers read in full.
- Standards bodies: IETF/CFRG, NIST, ETSI, KpqC, CACR, NGCC.
- Public code on GitHub, crates.io and Go module proxies (unauthenticated
  search only).

No source found describes the cancellation attack on any of the
constructions listed as instances.

## Partly checked sources

The book by Boyd, Mathuria and Stebila (2nd ed., 2020) is cited in the
paper for its general treatment of reflection as an adversary capability
(Chapter 1). The rest of the book was not searched for the cancellation.

## Unchecked sources

Yoneyama (Pairing 2010; ICISC 2011; IEICE E96-A 2013); Fujioka, Suzuki and
Yoneyama (WISA 2010; IEICE E95-A 2012); protocol Pi1 of Fujioka, Suzuki and
Ustaoglu (Pairing 2010); further papers in the FSXY line (Suzuki and
Yoneyama, CANS 2014; Yoneyama, IWSEC 2012 and INDOCRYPT 2013; Fujioka's
multiple-key-generator AKEs; the hierarchical and revocable hierarchical
ID-AKEs of Ishibashi and Yoneyama and of Okano et al.); Steinwandt and
Suarez Corona (AAECC 2014); the
journal versions of BCNP08 (IJACT 2009) and FSXY12 (DCC 2015); the thesis
and any journal version behind Alawatugoda 2016; ePrint 2018/114; about 35
further citing papers; an authenticated GitHub code search. Any of them may
contain a further instance or a prior description.
