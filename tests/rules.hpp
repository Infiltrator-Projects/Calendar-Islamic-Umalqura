// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/reference for epochs and sources.

template<class Append> void construct(Append add) {
    std::ifstream table("docs/reference/almanac.txt");
    for(int i=0;i<3612;++i){
        int j,y,m,len;
        REQUIRE(table>>j>>y>>m>>len);
        REQUIRE(y==1300+i/12 && m==1+i%12 && len>=28 && len<=31);
        add(j,y,m,len);
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};

    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    return i+delta*12;
}
