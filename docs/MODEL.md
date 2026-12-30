# Islamic Umm al-Qura Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Umm al-Qura is a published Saudi calendar. Its criteria and issued tables have changed. In current-era discussion both conjunction relative to sunset and moonset relative to sunset at Mecca matter. A modern visibility rule cannot reconstruct every earlier issued month. This edition freezes month starts for deterministic conversion.

The local almanac contains 3612 rows in order. Each line is JDN, AH year, month, days. Use index 12(Y−1300)+M−1, with M in 1–12. For a JDN select the greatest row start ≤J, then count from one. For the final sentinel use 2515427. Retain published anomalies, including 28- and 31-day months. For a compact representation encode each length minus 28 in two bits, with month 1 in bits 23–22. Prefix-sum from 2408762. Reject navigation beyond the table.
