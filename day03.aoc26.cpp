// AoC 2026 - Day 03 - Foggy Forest
// ================================

// date:  2026-12-03
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day03"          // <<===== adapt to day nr of AoC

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

// the data consists of a map of characters
typedef std::string DatumType;
typedef std::vector<DatumType> DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
    DatumType cDatum;

    // Each of these small maps contains one square:

//    cDatum = "#.###"; dData.push_back( cDatum );
//    cDatum = ".##.#"; dData.push_back( cDatum );
//    cDatum = "##.##"; dData.push_back( cDatum );
//    cDatum = ".#.#."; dData.push_back( cDatum );
//    cDatum = ".##.#"; dData.push_back( cDatum );

    // These maps each contain two squares:

//    cDatum = "#...#.."; dData.push_back( cDatum );
//    cDatum = "......."; dData.push_back( cDatum );
//    cDatum = "..#...#"; dData.push_back( cDatum );
//    cDatum = "......."; dData.push_back( cDatum );
//    cDatum = "#...#.."; dData.push_back( cDatum );
//    cDatum = "......."; dData.push_back( cDatum );
//    cDatum = "..#...#"; dData.push_back( cDatum );

    // This map contains 5 squares (four small and one large):

//    cDatum = "#.#.#"; dData.push_back( cDatum );
//    cDatum = "....."; dData.push_back( cDatum );
//    cDatum = "#.#.#"; dData.push_back( cDatum );
//    cDatum = "....."; dData.push_back( cDatum );
//    cDatum = "#.#.#"; dData.push_back( cDatum );

    // This map contains 30 squares:

//    cDatum = "#####"; dData.push_back( cDatum );
//    cDatum = "#####"; dData.push_back( cDatum );
//    cDatum = "#####"; dData.push_back( cDatum );
//    cDatum = "#####"; dData.push_back( cDatum );
//    cDatum = "#####"; dData.push_back( cDatum );

    // This map contains 196 squares (for part 2):
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
    cDatum = "#######"; dData.push_back( cDatum );
}

// file input - this function reads text file content one line at a time - adapt code to match your need for line parsing!
void ReadInputData( const std::string sFileName, DataStream &vData ) {

    std::ifstream dataFileStream( sFileName );
    vData.clear();
    std::string sLine;
    while (getline( dataFileStream, sLine )) {
        vData.push_back( sLine );
    }
    dataFileStream.close();
}

void GetData_TEST(   DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.test.txt"   ); ReadInputData( sInputFile, dData ); }
void GetData_PUZZLE( DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.puzzle.txt" ); ReadInputData( sInputFile, dData ); }

// ==========   CONSOLE OUTPUT FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions

// output to console for testing
void PrintDatum( DatumType &iData, bool bEndline = true ) {
    // define your datum printing code here
    std::cout << iData;
    if (bEndline) {
        std::cout << std::endl;
    }
}

// output to console for testing
void PrintDataStream( DataStream &dData ) {
    for (auto &e : dData) {
        PrintDatum( e );
    }
    std::cout << std::endl;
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

// returns true if dMap contains a square with size trySize and upper left
// corner point at (x, y)
bool SquareFound( DataStream &dMap, int x, int y, int trySize ) {
    return (
        dMap[y          ][x          ] == '#' &&
        dMap[y          ][x + trySize] == '#' &&
        dMap[y + trySize][x          ] == '#' &&
        dMap[y + trySize][x + trySize] == '#'
    );
}

// counts all squares included in dMap, by processing each point of dMap as a
// potential upper left corner point, and checking all possible sizes of squares
// from that corner point
// Note that the choice to consider each location as upper left corner point
// prevents duplicates
int GetNrSquaresFromMap1( DataStream &dMap ) {
    int nMapW = dMap[0].length();
    int nMapH = dMap.size();
    int nSquaresCount = 0;

    for (int y = 0; y < nMapH; y++) {
        for (int x = 0; x < nMapW; x++) {
            // determine potential largest size of square that fits in the map where
            // (x, y) is the square origin (= upper left corner)
            int nMaxSize = std::min( nMapH - y, nMapW - x ) - 1;
            for (int i = 1; i <= nMaxSize; i++) {
                if (SquareFound( dMap, x, y, i )) {
                    nSquaresCount += 1;
                }
            }
        }
    }
    return nSquaresCount;
}


// ----- PART 2

// Variation on the part 1 SquareFound() function. This one counts rotated squares as well.
// NOTE: rotations are characterised by
//   * upper left  corner shifting right
//   * upper right corner shifting down
//   * lower left  corner shifting up
//   * lower right corner shifting left
// all with the same shift distance
int SquaresFound( DataStream &dMap, int x, int y, int trySize ) {
    int nSquaresCount = 0;
    for (int i = 0; i < trySize; i++) {
        if (
            dMap[y              ][x           + i] == '#' &&
            dMap[y           + i][x + trySize    ] == '#' &&
            dMap[y + trySize - i][x              ] == '#' &&
            dMap[y + trySize    ][x + trySize - i] == '#'
        ) {
            nSquaresCount += 1;
        }
    }
    return nSquaresCount;
}

// very similar to part 1 code, the difference is that int SquaresFound() is called iso bool SquareFound()
int GetNrSquaresFromMap2( DataStream &dMap ) {
    int nMapW = dMap[0].length();
    int nMapH = dMap.size();
    int nSquaresCount = 0;

    for (int y = 0; y < nMapH; y++) {
        for (int x = 0; x < nMapW; x++) {
            // determine max size of square that fits in the map where (x, y) is the origin
            // (= upper left corner)
            int nMaxSize = std::min( nMapH - y, nMapW - x ) - 1;
            for (int i = 1; i <= nMaxSize; i++) {
                nSquaresCount += SquaresFound( dMap, x, y, i );
            }
        }
    }
    return nSquaresCount;
}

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
    int nAnswer1 = GetNrSquaresFromMap1( inputData );

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << nAnswer1 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here
    int nAnswer2 = GetNrSquaresFromMap2( inputData );

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << nAnswer2 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
