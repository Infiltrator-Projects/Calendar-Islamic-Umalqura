# Islamic Umm al-Qura Calendar · validation

[Reference manual, reconstruction and verification (PDF)](GUIDE.pdf)

The independent [period generator](../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **106,665 consecutive days**, JDN 2408762 through 2515426, in 3,612 represented periods. It checks every field and period start, walks both directions by 1, 7, 13 and 25 periods where the data permit and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2423999. The full English face must be `Friday, 1 Muharram 1343 AH`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.
