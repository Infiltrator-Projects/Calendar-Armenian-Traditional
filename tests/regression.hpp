// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void wide_domain(const API *p) {
    constexpr bool arm=true;
    constexpr int total=arm?13:12;
    using Wide=__int128_t;
    const auto start=[](I y,int m) -> Wide {
        I k=y-1;
        if constexpr(arm) return 1922868+Wide(k)*365+(m-1)*30;
        auto count=[&](int q){return k/q-(k%q<0);};
        Wide jan=1721426+Wide(k)*365+count(4)-count(100)+count(400);
        int months=m-1;
        return jan+30*months+(months+2)/3+(m>6 && y%4==0 && (y%100!=0 || y%400==0));
    };
    const auto length=[&](I y,int m){
        return int((m==total?start(y+1,1):start(y,m+1))-start(y,m));
    };
    const auto inspect=[&](I j,I y,int m,int d) {
        bool off=arm ? m==13 : (d==31 && m%6==0);
        compare(p,j,{y,m,d,0,off});
        I result=0;
        REQUIRE(p->period_start(p,j,&result) && result==j-(d-1));
        for(int delta : {INT32_MIN,-25,-1,0,1,25,INT32_MAX}) {
            if(d!=1 && !off && (delta < -1 || delta>1)) continue;
            for(bool annual : {true,false}) {
                I serial=I(m)-1+(annual?I(delta)*total:delta);
                int month=int((serial%total+total)%total)+1;
                I year=y+(serial-month+1)/total;
                Wide pos=start(year,month)+std::min(d,length(year,month))-1;
                bool ok=pos>=low && pos<=high;
                result=123;
                REQUIRE((annual?p->add_years:p->add_periods)(p,j,delta,&result)==ok);
                REQUIRE(result==(ok?pos:123));
            }
        }
    };
    I first=arm?-199:2000;
    for(I y=first;y<first+400;++y) for(int m=1;m<=total;++m)
        for(int d=1;d<=length(y,m);++d) inspect(I(start(y,m)+d-1),y,m,d);
    for(int k=0;k<740;++k) for(I j : {low+k,high-k}) {
        I a=-30000000000000000LL,b=-a;
        while(b-a>1) {
            I middle=a+(b-a)/2;
            if(start(middle,1)>j) b=middle; else a=middle;
        }
        int m=total;
        while(m>1 && start(a,m)>j) --m;
        inspect(j,a,m,int(j-start(a,m)+1));
        REQUIRE(label(p,j,3)==std::to_string(a));
    }
    auto catalogue=[&](std::string key,std::string locale){
        std::ifstream file("i18n/"+key+".po");
        std::vector<std::string> words;
        for(std::string line;std::getline(file,line);)
            if(line.starts_with("msgstr \"") && line.size()>9) words.push_back(line.substr(8,line.size()-9));
        REQUIRE(words.size()==(arm?13u:14u));
        REQUIRE(!setenv("LANGUAGE",locale.c_str(),1));
        for(int m=1;m<=total;++m) for(int d : {1,length(2024,m)}) {
            I j=I(start(2024,m)+d-1);
            bool off=!arm && m%6==0 && d==31;
            std::string num=off?(m==6?"L":"W"):std::to_string(d);
            std::string full=off?words[11+m/6]+", 2024":num+" "+words[m-1]+" 2024";
            REQUIRE(label(p,j,1)==num && label(p,j,2)==words[m-1]);
            REQUIRE(label(p,j,3)=="2024" && label(p,j,4)==full && label(p,j,5)==full);
        }
    };
    std::ifstream file("i18n/LINGUAS");
    int count=0;
    for(std::string key;file>>key;++count) catalogue(key,key);
    REQUIRE(count==10);
    catalogue("de","de_DE.UTF-8"); catalogue("fr","zz:fr-CA");
    catalogue("ja","ja_JP.utf8"); catalogue("en_AU","C.UTF-8");
    catalogue("ru","RU-ru"); catalogue("pt_BR","pt_BR.UTF-8");
    catalogue("es","es_MX"); catalogue("it","it_IT");
    unsetenv("LANGUAGE");unsetenv("LC_ALL");unsetenv("LC_MESSAGES");
    REQUIRE(!setenv("LANG","de_DE.UTF-8",1));
    REQUIRE(label(p,2451545,2)==(arm?"Aracʿ":"Januar"));
    REQUIRE(!setenv("LANGUAGE","en",1));
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 1332, 3, 19, 0, false},
        {2408762, true, 1332, 3, 20, 0, false},
        {2440588, true, 1419, 6, 1, 0, false},
        {2451545, true, 1449, 6, 8, 0, false},
        {2460311, true, 1473, 6, 14, 0, false},
        {2518000, true, 1631, 7, 3, 0, false},
        {2518001, true, 1631, 7, 4, 0, false},
        {260090, true, -4555, 6, 13, 0, false},
        {594571, true, -3639, 11, 4, 0, false},
        {1244983, true, -1857, 10, 16, 0, false},
        {1721269, true, -552, 9, 7, 0, false},
        {2073154, true, 412, 10, 2, 0, false},
        {2337169, true, 1136, 1, 27, 0, false},
        {2415084, true, 1349, 7, 17, 0, false},
        {2416293, true, 1352, 11, 11, 0, false},
        {2417556, true, 1356, 4, 24, 0, false},
        {2418189, true, 1358, 1, 17, 0, false},
        {2419449, true, 1361, 7, 2, 0, false},
        {2420712, true, 1364, 12, 20, 0, false},
        {2421975, true, 1368, 6, 3, 0, false},
        {2422608, true, 1370, 2, 26, 0, false},
        {2423871, true, 1373, 8, 14, 0, false},
        {2425131, true, 1377, 1, 24, 0, false},
        {2426391, true, 1380, 7, 9, 0, false},
        {2427021, true, 1382, 3, 29, 0, false},
        {2428278, true, 1385, 9, 11, 0, false},
        {2429541, true, 1389, 2, 24, 0, false},
        {2430801, true, 1392, 8, 9, 0, false},
        {2431431, true, 1394, 4, 29, 0, false},
        {2432694, true, 1397, 10, 17, 0, false},
        {2433957, true, 1401, 3, 30, 0, false},
        {2435220, true, 1404, 9, 18, 0, false},
        {2435853, true, 1406, 6, 11, 0, false},
        {2437116, true, 1409, 11, 29, 0, false},
        {2438373, true, 1413, 5, 6, 0, false},
        {2439636, true, 1416, 10, 24, 0, false},
        {2440896, true, 1420, 4, 4, 0, false},
        {2441526, true, 1421, 12, 29, 0, false},
        {2442789, true, 1425, 6, 12, 0, false},
        {2444049, true, 1428, 11, 27, 0, false},
        {2445309, true, 1432, 5, 7, 0, false},
        {2445939, true, 1434, 1, 27, 0, false},
        {2447202, true, 1437, 7, 15, 0, false},
        {2448465, true, 1440, 13, 3, 0, true},
        {2449725, true, 1444, 6, 13, 0, false},
        {2450349, true, 1446, 2, 27, 0, false},
        {2451323, true, 1448, 11, 1, 0, false},
        {2451744, true, 1449, 12, 27, 0, false},
        {2452165, true, 1451, 2, 18, 0, false},
        {2452578, true, 1452, 4, 6, 0, false},
        {2453838, true, 1455, 9, 21, 0, false},
        {2455101, true, 1459, 3, 4, 0, false},
        {2456361, true, 1462, 8, 19, 0, false},
        {2456994, true, 1464, 5, 12, 0, false},
        {2458257, true, 1467, 10, 30, 0, false},
        {2459517, true, 1471, 4, 10, 0, false},
        {2460780, true, 1474, 9, 28, 0, false},
        {2461410, true, 1476, 6, 18, 0, false},
        {2462670, true, 1479, 12, 3, 0, false},
        {2463933, true, 1483, 5, 16, 0, false},
        {2465193, true, 1486, 11, 1, 0, false},
        {2466456, true, 1490, 4, 14, 0, false},
        {2467083, true, 1492, 1, 1, 0, false},
        {2468343, true, 1495, 6, 16, 0, false},
        {2469603, true, 1498, 12, 1, 0, false},
        {2470863, true, 1502, 5, 11, 0, false},
        {2471496, true, 1504, 2, 4, 0, false},
        {2472759, true, 1507, 7, 22, 0, false},
        {2474007, true, 1510, 12, 25, 0, false},
        {2475267, true, 1514, 6, 5, 0, false},
        {2475900, true, 1516, 2, 28, 0, false},
        {2477160, true, 1519, 8, 13, 0, false},
        {2478423, true, 1523, 1, 26, 0, false},
        {2479686, true, 1526, 7, 14, 0, false},
        {2480313, true, 1528, 4, 1, 0, false},
        {2481576, true, 1531, 9, 19, 0, false},
        {2482839, true, 1535, 3, 2, 0, false},
        {2484102, true, 1538, 8, 20, 0, false},
        {2484732, true, 1540, 5, 10, 0, false},
        {2485992, true, 1543, 10, 25, 0, false},
        {2487255, true, 1547, 4, 8, 0, false},
        {2494723, true, 1567, 9, 26, 0, false},
        {2742006, true, 2245, 3, 19, 0, false},
        {3236475, true, 3599, 12, 8, 0, false},
        {3949153, true, 5552, 6, 21, 0, false},
        {4678466, true, 7550, 8, 4, 0, false},
        {5373481, true, 9454, 9, 29, 0, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408743},
        {2408761, 1, -25, true, 2408061},
        {2408761, 1, -1, true, 2408731},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408791},
        {2408761, 1, 25, true, 2409461},
        {2408761, 2, -25, true, 2399636},
        {2408761, 2, -1, true, 2408396},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409126},
        {2408761, 2, 25, true, 2417886},
        {2408762, 0, 0, true, 2408743},
        {2408762, 1, -25, true, 2408062},
        {2408762, 1, -1, true, 2408732},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408792},
        {2408762, 1, 25, true, 2409462},
        {2408762, 2, -25, true, 2399637},
        {2408762, 2, -1, true, 2408397},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409127},
        {2408762, 2, 25, true, 2417887},
        {2440588, 0, 0, true, 2440588},
        {2440588, 1, -25, true, 2439888},
        {2440588, 1, -1, true, 2440558},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440618},
        {2440588, 1, 25, true, 2441288},
        {2440588, 2, -25, true, 2431463},
        {2440588, 2, -1, true, 2440223},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440953},
        {2440588, 2, 25, true, 2449713},
        {2451545, 0, 0, true, 2451538},
        {2451545, 1, -25, true, 2450845},
        {2451545, 1, -1, true, 2451515},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451575},
        {2451545, 1, 25, true, 2452245},
        {2451545, 2, -25, true, 2442420},
        {2451545, 2, -1, true, 2451180},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451910},
        {2451545, 2, 25, true, 2460670},
        {2460311, 0, 0, true, 2460298},
        {2460311, 1, -25, true, 2459611},
        {2460311, 1, -1, true, 2460281},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460341},
        {2460311, 1, 25, true, 2461011},
        {2460311, 2, -25, true, 2451186},
        {2460311, 2, -1, true, 2459946},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460676},
        {2460311, 2, 25, true, 2469436},
        {2518000, 0, 0, true, 2517998},
        {2518000, 1, -25, true, 2517300},
        {2518000, 1, -1, true, 2517970},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518030},
        {2518000, 1, 25, true, 2518700},
        {2518000, 2, -25, true, 2508875},
        {2518000, 2, -1, true, 2517635},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518365},
        {2518000, 2, 25, true, 2527125},
        {2518001, 0, 0, true, 2517998},
        {2518001, 1, -25, true, 2517301},
        {2518001, 1, -1, true, 2517971},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518031},
        {2518001, 1, 25, true, 2518701},
        {2518001, 2, -25, true, 2508876},
        {2518001, 2, -1, true, 2517636},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518366},
        {2518001, 2, 25, true, 2527126},
        {2460311, 1, -1, true, 2460281},
        {2460345, 0, 0, true, 2460328},
        {2460379, 2, 1, true, 2460744},
        {2460430, 1, 1, true, 2460460},
        {2460464, 2, 1, true, 2460829},
        {2460515, 1, 1, true, 2460545},
        {2460549, 2, -1, true, 2460184},
        {2460600, 1, -1, true, 2460570},
        {2460634, 2, -1, true, 2460269},
        {2460685, 1, -1, true, 2460655},
        {2460719, 0, 0, true, 2460693},
        {2460753, 2, 1, true, 2461118},
        {2460804, 0, 0, true, 2460783},
        {2460838, 2, 1, true, 2461203},
        {2460889, 1, 1, true, 2460919},
        {2460923, 2, -1, true, 2460558},
        {2460974, 1, 1, true, 2461004},
        {2461008, 2, -1, true, 2460643},
        {2461059, 1, -1, true, 2461029},
        {2461093, 0, 0, true, 2461088},
        {2461144, 1, -1, true, 2461114},
        {2461178, 0, 0, true, 2461178},
        {2461212, 2, 1, true, 2461577},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461662},
        {2461348, 1, 1, true, 2461378},
        {2461382, 2, -1, true, 2461017},
        {2461433, 1, -1, true, 2461403},
        {2461467, 2, -1, true, 2461102},
        {2461518, 1, -1, true, 2461488},
        {2461552, 0, 0, true, 2461543},
        {2461586, 2, 1, true, 2461951},
        {2461637, 0, 0, true, 2461608},
        {2461671, 2, 1, true, 2462036},
        {2461722, 1, 1, true, 2461752},
        {2461756, 2, 1, true, 2462121},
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
    wide_domain(p);
    std::puts("Matched 200 fixed cases and calendar boundary checks");
}
