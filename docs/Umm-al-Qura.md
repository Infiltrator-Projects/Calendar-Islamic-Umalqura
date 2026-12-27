# Umm al-Qura reference dates

The historical range uses [HijriDate 2.7.0](https://pypi.org/project/hijridate/2.7.0/) month boundaries. The adjacent years use the previous projection. An optional independent audit runs with `python3 tests/audit-ummalqura.py "build/Islamic Umm al-Qura Calendar.so"` and requires that specific version of HijriDate. The runtime has no Python dependency.

Each row below retains the old generated expectation. Fixture indices start at zero. All inputs and all three pre-existing authority cases stay unchanged. For movement by whole months and years, preserve the day and clamp it to the target month length.

| Suite | Index | Operation | Arguments | Original | Reference |
|---|---:|---|---|---|---|
| reference | 24 | fields | [2440588] | [True, 1389, 10, 22, 0, False] | [True, 1389, 10, 23, 0, False] |
| reference | 25 | start | [2440588] | [True, 2440567] | [True, 2440566] |
| reference | 27 | periods | [2440588, -1] | [True, 2440559] | [True, 2440558] |
| reference | 32 | years | [2440588, -1] | [True, 2440233] | [True, 2440234] |
| reference | 34 | years | [2440588, 1] | [True, 2440942] | [True, 2440943] |
| reference | 43 | years | [2451545, -25] | [True, 2442686] | [True, 2442685] |
| reference | 44 | years | [2451545, -1] | [True, 2451191] | [True, 2451190] |
| accuracy | 15 | fields | [2428908] | [True, 1356, 11, 7, 0, False] | [True, 1356, 11, 8, 0, False] |
| accuracy | 16 | fields | [2430168] | [True, 1360, 5, 26, 0, False] | [True, 1360, 5, 28, 0, False] |
| accuracy | 17 | fields | [2430801] | [True, 1362, 3, 10, 0, False] | [True, 1362, 3, 11, 0, False] |
| accuracy | 19 | fields | [2432694] | [True, 1367, 7, 13, 0, False] | [True, 1367, 7, 14, 0, False] |
| accuracy | 24 | fields | [2437746] | [True, 1381, 10, 15, 0, False] | [True, 1381, 10, 16, 0, False] |
| accuracy | 25 | fields | [2438373] | [True, 1383, 7, 22, 0, False] | [True, 1383, 7, 23, 0, False] |
| accuracy | 26 | fields | [2439636] | [True, 1387, 2, 15, 0, False] | [True, 1387, 2, 16, 0, False] |
| accuracy | 29 | fields | [2442789] | [True, 1396, 1, 9, 0, False] | [True, 1396, 1, 10, 0, False] |
| accuracy | 30 | fields | [2443416] | [True, 1397, 10, 15, 0, False] | [True, 1397, 10, 16, 0, False] |
| accuracy | 31 | fields | [2444679] | [True, 1401, 5, 8, 0, False] | [True, 1401, 5, 9, 0, False] |
| accuracy | 32 | fields | [2445309] | [True, 1403, 2, 19, 0, False] | [True, 1403, 2, 20, 0, False] |
| accuracy | 33 | fields | [2446572] | [True, 1406, 9, 12, 0, False] | [True, 1406, 9, 13, 0, False] |
| accuracy | 34 | fields | [2447202] | [True, 1408, 6, 21, 0, False] | [True, 1408, 6, 22, 0, False] |
| accuracy | 35 | fields | [2448465] | [True, 1412, 1, 15, 0, False] | [True, 1412, 1, 16, 0, False] |
| accuracy | 36 | fields | [2449095] | [True, 1413, 10, 24, 0, False] | [True, 1413, 10, 25, 0, False] |
| accuracy | 37 | fields | [2450349] | [True, 1417, 5, 8, 0, False] | [True, 1417, 5, 10, 0, False] |
| accuracy | 38 | fields | [2450979] | [True, 1419, 2, 19, 0, False] | [True, 1419, 2, 20, 0, False] |
| accuracy | 60 | fields | [2470236] | [True, 1473, 6, 21, 0, False] | [True, 1473, 6, 22, 0, False] |
| accuracy | 63 | fields | [2472759] | [True, 1480, 8, 5, 0, False] | [True, 1480, 8, 6, 0, False] |
| accuracy | 65 | fields | [2474637] | [True, 1485, 11, 22, 0, False] | [True, 1485, 11, 23, 0, False] |
| accuracy | 66 | fields | [2475900] | [True, 1489, 6, 15, 0, False] | [True, 1489, 6, 16, 0, False] |
| accuracy | 69 | fields | [2478423] | [True, 1496, 7, 28, 0, False] | [True, 1496, 7, 29, 0, False] |
