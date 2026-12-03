// AoC 2026 - Day 02 - Fulminating Farmland
// ========================================

// date:  2026-12-02
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day02"          // <<===== adapt to day nr of AoC

#include <iostream>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <vector>

#include "../flcTimer.h"
#include "../parse_functions.h"
#include "my_utility.h"

// ==========   PROGRAM STAGING

enum eProgPhase {     // what stage are you in - set at start of main()
    EXAMPLE = 0,      //    1. start with hard coded examples to test your implemented solution on the example test sets
    TEST,             //    2. read the example test set from file, to test on your file reading and parsing
    PUZZLE            //    3. put your algorithm to work on the full scale puzzle data
} glbProgPhase;

std::string ProgPhase2string() {
    switch (glbProgPhase) {
        case EXAMPLE: return "EXAMPLE";
        case TEST   : return "TEST"   ;
        case PUZZLE : return "PUZZLE" ;
    }
    return "unknown";
}

// ==========   INPUT DATA STRUCTURES          <<===== adapt to match columns of input file

// the data consists of characters - so there isn't even a DatumType today!
typedef std::string DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
//    dData = "obbvb";   // part 1 - examples 1 and 2
    dData = "roygbv";

//    dData = "rybryb";               // part 2 - example 1
//    dData = "vrvbvg";               //          example 2
//    dData = "groovyyoyo";           //          example 3
//    dData = "roygbvroygbvroygbv";   //          example 4
}

// since the input data is very compact, I decided not to do file reading for today's puzzle

void GetData_TEST(   DataStream &dData ) {
//    dData = "vbgyor";
    dData = "vvvvvv";
}

void GetData_PUZZLE( DataStream &dData ) {
    dData = "ggyogrvoogvorryrvgogovvggrggogoogoyvgggyggyyvoorggogovgggoovyrgvgrgvygvggyggogrorrogovvovoyvgoogvogygovygovovrvgyvooyooggvrgvogvroovgoggooygygrogooyvooygygogyyoyoorgvvvggorygoogggogovvyr"
            "oggoggoggyggogrggyvggvvggoorggogvggorvrgvvoogoyrggyyyyyorrrvvvogygyvrvgovrgygyvgoovorgoyggvoygyrgggggyggogvoyggrgyggvogooorgvyogyoorgygggovgrvyooygoyorogggygyroororroygroyroygoryyogooggy"
            "ygggyovgggoygyvrovvgrvgovoooorgggyvogvvvorvooggovoyyovyvgovvggovgvooooogorogogooygyovyvorgvoooooyoygvyyggggyogrvoyogogvgyrrvggygggyvgvggyggvggyyorrrgogogogvyyvvogyvoygyvyvvoyrrgvgvgggrgo"
            "yyoyygooggorooyrgorvooyrrygoogyroogggrorgggygogyoovgyrgyovgrvgovogryyvgygvgyvoggyrygyrgvooyoygvyrorvyoogrooyvyogogyyoggvgoorovovrgggoggvgyrggoygyggyrrgygvyoyooygrgvvgovgygoogvyrrgoovgvgr"
            "yoggoggrogoyyrrvggogogoogrorovoooooyoyooooogrvgororyvoggrovrooogyvggrgorgygryvogvgogvooovoovggrggvgyvgyvyogoyovgvgogorvgvyovyryyggyggvgrovrvgvrgroyyrvrgyggygoygyvggrygoygogoggyvroygvgoor"
            "yrgyyygyroygyovgo";
}

// ==========   CONSOLE OUTPUT FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions

// output to console for testing
void PrintDataStream( DataStream &dData ) {
    std::cout << dData << std::endl;
}

// ==========   PROGRAM STAGING

// populates input data, by calling the appropriate input function that is associated
// with the global program phase var
void GetInput( DataStream &dData, bool bDisplay = false ) {

    switch( glbProgPhase ) {
        case EXAMPLE: GetData_EXAMPLE( dData ); break;
        case TEST:    GetData_TEST(    dData ); break;
        case PUZZLE:  GetData_PUZZLE(  dData ); break;
        default: std::cout << "ERROR: GetInput() --> unknown program phase: " << glbProgPhase << std::endl;
    }
    // display to console if so desired (for debugging)
    if (bDisplay) {
        PrintDataStream( dData );
    }
}

// ==========   PUZZLE SPECIFIC SOLUTIONS

// ----- PART 1

// emulates the pattern "roygbv" in a circular fashion, keeping track of the cursor and the distance traveled
class cPattern {
private:
    std::string sPatt = "roygbv";
    int nLen = sPatt.length();
    int nCursor = 0;  // wraps around
    int nCycles = 0;  // for counting number of wrap arounds

public:

    int GetCursor() {   return                  nCursor; }
    int GetDistance() { return nCycles * nLen + nCursor; }

    void Advance( char cTarget ) {
        int nOffset = -1;  // negative value flags "not found yet"
        for (int i = nCursor + 1; i < nLen && nOffset < 0; i++) {
            if (sPatt[i] == cTarget) {
                nOffset = i;
            }
        }
        if (nOffset < 0) {
            nCycles += 1;
            for (int i = 0; i < nLen && nOffset < 0; i++) {
                if (sPatt[i] == cTarget) {
                    nOffset = i;
                }
            }
        }
        nCursor = nOffset;
    }

    // used for testing part 1
    void Print() {
        for (int i = 0; i < nCycles + 1; i++) {
            std::cout << "roygbv";
        }
        std::cout << std::endl;
        for (int i = 0; i < GetDistance(); i++) {
            std::cout << " ";
        }
        std::cout << "^" << std::endl;
    }

    void Reset() {
        nCursor = 0;
        nCycles = 0;
    }
};

// ----- PART 2

// Solution for part 2 is implemented in main()

// ==========   MAIN()

int main()
{
    glbProgPhase = PUZZLE;     // program phase to EXAMPLE, TEST or PUZZLE
    std::cout << "Phase: " << ProgPhase2string() << std::endl << std::endl;
    flcTimer tmr;

/* ========== */   tmr.StartTiming();   // ============================================vvvvv

    // get input data, depending on the glbProgPhase (example, test, puzzle)
    DataStream inputData;
    GetInput( inputData, glbProgPhase != PUZZLE );
    DataStream part2Data = inputData;
    std::cout << "Data stats - size of data stream " << inputData.size() << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 0 - input data preparation: " );   // =========================^^^^^vvvvv

    // part 1 code here
    cPattern myPatt;
//    myPatt.Print();
    for (int i = 0; i < (int)inputData.size(); i++) {
        myPatt.Advance( inputData[i] );

//        myPatt.Print();
//        std::cout << "Cursor = " << myPatt.GetCursor() << ", distance = " << myPatt.GetDistance() << std::endl;
    }


    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << myPatt.GetDistance() << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here

    // collect countings of all colours in a separate std::vector
    std::vector<int> vCounts = { 0, 0, 0, 0, 0, 0 };
    for (int i = 0; i < (int)inputData.size(); i++) {
        switch (inputData[i]) {
            case 'r': vCounts[0] += 1; break;
            case 'o': vCounts[1] += 1; break;
            case 'y': vCounts[2] += 1; break;
            case 'g': vCounts[3] += 1; break;
            case 'b': vCounts[4] += 1; break;
            case 'v': vCounts[5] += 1; break;
            default: std::cout << "error - main(): unidentified character in collecting counts: " << inputData[i] << std::endl;
        }
    }

    myPatt.Reset();
    for (int i = 0; i < vCounts[0]; i++) { myPatt.Advance( 'r' ); }  // if you run out of 'r's, the 'v's yield largest distance,
    for (int i = 0; i < vCounts[5]; i++) { myPatt.Advance( 'v' ); }  //                   'v'       'b'                          etc
    for (int i = 0; i < vCounts[4]; i++) { myPatt.Advance( 'b' ); }
    for (int i = 0; i < vCounts[3]; i++) { myPatt.Advance( 'g' ); }
    for (int i = 0; i < vCounts[2]; i++) { myPatt.Advance( 'y' ); }
    for (int i = 0; i < vCounts[1]; i++) { myPatt.Advance( 'o' ); }

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << myPatt.GetDistance() << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
