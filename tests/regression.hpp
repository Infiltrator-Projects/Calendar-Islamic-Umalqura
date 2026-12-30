// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, false, 12345, 12, 23, 4, true},
        {2408762, true, 1300, 1, 1, 0, false},
        {2440588, true, 1389, 10, 23, 0, false},
        {2451545, true, 1420, 9, 24, 0, false},
        {2460311, true, 1445, 6, 19, 0, false},
        {2518000, false, 12345, 12, 23, 4, true},
        {2518001, false, 12345, 12, 23, 4, true},
        {2415084, true, 1317, 11, 3, 0, false},
        {2415666, true, 1319, 6, 24, 0, false},
        {2416926, true, 1323, 1, 14, 0, false},
        {2417556, true, 1324, 10, 25, 0, false},
        {2418819, true, 1328, 5, 18, 0, false},
        {2419449, true, 1330, 2, 27, 0, false},
        {2420712, true, 1333, 9, 20, 0, false},
        {2421345, true, 1335, 7, 4, 0, false},
        {2422608, true, 1339, 1, 27, 0, false},
        {2423238, true, 1340, 11, 6, 0, false},
        {2424501, true, 1344, 5, 30, 0, false},
        {2425131, true, 1346, 3, 11, 0, false},
        {2426391, true, 1349, 9, 30, 0, false},
        {2427021, true, 1351, 7, 10, 0, false},
        {2428278, true, 1355, 1, 27, 0, false},
        {2428908, true, 1356, 11, 8, 0, false},
        {2430168, true, 1360, 5, 28, 0, false},
        {2430801, true, 1362, 3, 11, 0, false},
        {2432064, true, 1365, 10, 4, 0, false},
        {2432694, true, 1367, 7, 14, 0, false},
        {2433957, true, 1371, 2, 6, 0, false},
        {2434590, true, 1372, 11, 20, 0, false},
        {2435853, true, 1376, 6, 13, 0, false},
        {2436483, true, 1378, 3, 22, 0, false},
        {2437746, true, 1381, 10, 16, 0, false},
        {2438373, true, 1383, 7, 23, 0, false},
        {2439636, true, 1387, 2, 16, 0, false},
        {2440896, true, 1390, 9, 5, 0, false},
        {2441526, true, 1392, 6, 16, 0, false},
        {2442789, true, 1396, 1, 10, 0, false},
        {2443416, true, 1397, 10, 16, 0, false},
        {2444679, true, 1401, 5, 9, 0, false},
        {2445309, true, 1403, 2, 20, 0, false},
        {2446572, true, 1406, 9, 13, 0, false},
        {2447202, true, 1408, 6, 22, 0, false},
        {2448465, true, 1412, 1, 16, 0, false},
        {2449095, true, 1413, 10, 25, 0, false},
        {2450349, true, 1417, 5, 10, 0, false},
        {2450979, true, 1419, 2, 20, 0, false},
        {2451534, true, 1420, 9, 13, 0, false},
        {2451744, true, 1421, 4, 16, 0, false},
        {2452165, true, 1422, 6, 24, 0, false},
        {2452578, true, 1423, 8, 24, 0, false},
        {2453838, true, 1427, 3, 14, 0, false},
        {2454468, true, 1428, 12, 23, 0, false},
        {2455731, true, 1432, 7, 16, 0, false},
        {2456361, true, 1434, 4, 27, 0, false},
        {2457624, true, 1437, 11, 20, 0, false},
        {2458257, true, 1439, 9, 3, 0, false},
        {2459517, true, 1443, 3, 23, 0, false},
        {2460147, true, 1445, 1, 3, 0, false},
        {2461410, true, 1448, 7, 26, 0, false},
        {2462043, true, 1450, 5, 9, 0, false},
        {2463303, true, 1453, 11, 29, 0, false},
        {2464563, true, 1457, 6, 19, 0, false},
        {2465193, true, 1459, 3, 28, 0, false},
        {2466456, true, 1462, 10, 22, 0, false},
        {2467083, true, 1464, 7, 29, 0, false},
        {2468343, true, 1468, 2, 19, 0, false},
        {2468973, true, 1469, 11, 28, 0, false},
        {2470236, true, 1473, 6, 22, 0, false},
        {2470863, true, 1475, 3, 29, 0, false},
        {2472126, true, 1478, 10, 22, 0, false},
        {2472759, true, 1480, 8, 6, 0, false},
        {2474007, true, 1484, 2, 13, 0, false},
        {2474637, true, 1485, 11, 23, 0, false},
        {2475900, true, 1489, 6, 16, 0, false},
        {2476527, true, 1491, 3, 23, 0, false},
        {2477790, true, 1494, 10, 17, 0, false},
        {2478423, true, 1496, 7, 29, 0, false},
        {2479686, true, 1500, 2, 22, 0, false},
        {2480313, true, 1501, 11, 30, 0, false},
        {2481576, true, 1505, 6, 22, 0, false},
        {2482209, true, 1507, 4, 5, 0, false},
        {2483472, true, 1510, 10, 28, 0, false},
        {2484102, true, 1512, 8, 8, 0, false},
        {2485365, true, 1516, 3, 1, 0, false},
        {2485992, true, 1517, 12, 9, 0, false},
        {2487255, true, 1521, 7, 2, 0, false},
        {2494723, true, 1542, 7, 28, 0, false},
        {2423999, true, 1343, 1, 1, 0, false},
        {2444240, true, 1400, 2, 13, 0, false},
        {2469919, true, 1472, 8, 1, 0, false},
        {2415080, true, 1317, 10, 29, 0, false},
        {2451604, true, 1420, 11, 23, 0, false},
        {2460676, true, 1446, 6, 30, 0, false},
        {2408762, true, 1300, 1, 1, 0, false},
        {2515426, true, 1600, 12, 30, 0, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, false, 1234567890},
        {2408761, 1, -25, false, 1234567890},
        {2408761, 1, -1, false, 1234567890},
        {2408761, 1, 0, false, 1234567890},
        {2408761, 1, 1, false, 1234567890},
        {2408761, 1, 25, false, 1234567890},
        {2408761, 2, -25, false, 1234567890},
        {2408761, 2, -1, false, 1234567890},
        {2408761, 2, 0, false, 1234567890},
        {2408761, 2, 1, false, 1234567890},
        {2408761, 2, 25, false, 1234567890},
        {2408762, 0, 0, true, 2408762},
        {2408762, 1, -25, false, 1234567890},
        {2408762, 1, -1, false, 1234567890},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408792},
        {2408762, 1, 25, true, 2409500},
        {2408762, 2, -25, false, 1234567890},
        {2408762, 2, -1, false, 1234567890},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409116},
        {2408762, 2, 25, true, 2417621},
        {2440588, 0, 0, true, 2440566},
        {2440588, 1, -25, true, 2439849},
        {2440588, 1, -1, true, 2440558},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440617},
        {2440588, 1, 25, true, 2441326},
        {2440588, 2, -25, true, 2431728},
        {2440588, 2, -1, true, 2440234},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440943},
        {2440588, 2, 25, true, 2449447},
        {2451545, 0, 0, true, 2451522},
        {2451545, 1, -25, true, 2450807},
        {2451545, 1, -1, true, 2451515},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451575},
        {2451545, 1, 25, true, 2452283},
        {2451545, 2, -25, true, 2442685},
        {2451545, 2, -1, true, 2451190},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451899},
        {2451545, 2, 25, true, 2460404},
        {2460311, 0, 0, true, 2460293},
        {2460311, 1, -25, true, 2459572},
        {2460311, 1, -1, true, 2460282},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460341},
        {2460311, 1, 25, true, 2461049},
        {2460311, 2, -25, true, 2451451},
        {2460311, 2, -1, true, 2459957},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460665},
        {2460311, 2, 25, true, 2469170},
        {2518000, 0, 0, false, 1234567890},
        {2518000, 1, -25, false, 1234567890},
        {2518000, 1, -1, false, 1234567890},
        {2518000, 1, 0, false, 1234567890},
        {2518000, 1, 1, false, 1234567890},
        {2518000, 1, 25, false, 1234567890},
        {2518000, 2, -25, false, 1234567890},
        {2518000, 2, -1, false, 1234567890},
        {2518000, 2, 0, false, 1234567890},
        {2518000, 2, 1, false, 1234567890},
        {2518000, 2, 25, false, 1234567890},
        {2518001, 0, 0, false, 1234567890},
        {2518001, 1, -25, false, 1234567890},
        {2518001, 1, -1, false, 1234567890},
        {2518001, 1, 0, false, 1234567890},
        {2518001, 1, 1, false, 1234567890},
        {2518001, 1, 25, false, 1234567890},
        {2518001, 2, -25, false, 1234567890},
        {2518001, 2, -1, false, 1234567890},
        {2518001, 2, 0, false, 1234567890},
        {2518001, 2, 1, false, 1234567890},
        {2518001, 2, 25, false, 1234567890},
        {2460311, 1, -1, true, 2460282},
        {2460345, 0, 0, true, 2460323},
        {2460379, 2, 1, true, 2460734},
        {2460430, 1, 1, true, 2460459},
        {2460464, 2, 1, true, 2460819},
        {2460515, 1, 1, true, 2460544},
        {2460549, 2, -1, true, 2460195},
        {2460600, 1, -1, true, 2460570},
        {2460634, 2, -1, true, 2460280},
        {2460685, 1, -1, true, 2460655},
        {2460719, 0, 0, true, 2460707},
        {2460753, 2, 1, true, 2461107},
        {2460804, 0, 0, true, 2460795},
        {2460838, 2, 1, true, 2461193},
        {2460889, 1, 1, true, 2460918},
        {2460923, 2, -1, true, 2460569},
        {2460974, 1, 1, true, 2461004},
        {2461008, 2, -1, true, 2460653},
        {2461059, 1, -1, true, 2461030},
        {2461093, 0, 0, true, 2461090},
        {2461144, 1, -1, true, 2461114},
        {2461178, 0, 0, true, 2461149},
        {2461212, 2, 1, true, 2461567},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461652},
        {2461348, 1, 1, true, 2461378},
        {2461382, 2, -1, true, 2461028},
        {2461433, 1, -1, true, 2461403},
        {2461467, 2, -1, true, 2461112},
        {2461518, 1, -1, true, 2461488},
        {2461552, 0, 0, true, 2461533},
        {2461586, 2, 1, true, 2461940},
        {2461637, 0, 0, true, 2461621},
        {2461671, 2, 1, true, 2462026},
        {2461722, 1, 1, true, 2461751},
        {2461756, 2, 1, true, 2462111},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en", 2460311, 5, "Monday, 19 Jumada II 1445 AH"},
        {"en_AU", 2415080, 5, "Thursday, 29 Shawwal 1317 AH"},
        {"en_AU", 2451604, 5, "Tuesday, 23 Dhuʻl-Qiʻdah 1420 AH"},
        {"en_AU", 2460676, 5, "Tuesday, 30 Jumada II 1446 AH"},
        {"en_AU", 2408762, 5, "Sunday, 1 Muharram 1300 AH"},
        {"en_AU", 2515426, 5, "Friday, 30 Dhuʻl-Hijjah 1600 AH"},
        {"ar", 2460375, 5, "الثلاثاء, ٢٤ شعبان ١٤٤٥ هـ"},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 204 fixed cases and calendar boundary checks");
}
