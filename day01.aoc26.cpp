// AoC 2026 - Day 01 - Dusty Shed
// ==============================

// date:  2026-12-01
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day01"          // <<===== adapt to day nr of AoC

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

// the input data is just a stream of numbers
typedef int DatumType;
typedef std::vector<DatumType> DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
    DatumType cDatum;

    cDatum = 57; dData.push_back( cDatum );
    cDatum = 57; dData.push_back( cDatum );
    cDatum = 55; dData.push_back( cDatum );
    cDatum = 57; dData.push_back( cDatum );
    cDatum = 76; dData.push_back( cDatum );
    cDatum = 78; dData.push_back( cDatum );
    cDatum = 57; dData.push_back( cDatum );
    cDatum = 45; dData.push_back( cDatum );
    cDatum = 43; dData.push_back( cDatum );
    cDatum = 78; dData.push_back( cDatum );
    cDatum = 43; dData.push_back( cDatum );
    cDatum = 76; dData.push_back( cDatum );
    cDatum = 43; dData.push_back( cDatum );
    cDatum = 78; dData.push_back( cDatum );
    cDatum = 57; dData.push_back( cDatum );
    cDatum = 45; dData.push_back( cDatum );
    cDatum = 57; dData.push_back( cDatum );
    cDatum = 76; dData.push_back( cDatum );
    cDatum = 43; dData.push_back( cDatum );
    cDatum = 43; dData.push_back( cDatum );
    cDatum = 76; dData.push_back( cDatum );
}

// file input - this function reads text file content one line at a time - adapt code to match your need for line parsing!
void ReadInputData( const std::string sFileName, DataStream &vData ) {

    std::ifstream dataFileStream( sFileName );
    vData.clear();
    std::string sLine;
    while (getline( dataFileStream, sLine )) {
        vData.push_back( stoi( sLine ));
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

// Use a std::map to create a histogram of the input data
#include <map>

typedef std::map<int, int>           MapType;
typedef std::map<int, int>::iterator MapIter;

// For sorting the histogram, I need a stream of integer pairs (tuples)
// (could have used std::pair<> but found it too much of a hassle)
typedef struct sTupleType {
    int fst, scd;
} TupleType;
typedef std::vector<TupleType> TupleStream;

class cHist {
private:
    MapType mHist;
public:
    void Init() {
        mHist.clear();
    }

    bool ContainsValue( int nValue ) {
        return mHist.find( nValue ) != mHist.end();
    }

    void AddValue( int nValue ) {
        if (ContainsValue( nValue )) {
            mHist[nValue] += 1;
        } else {
            mHist.insert( std::make_pair( nValue, 1 ));
        }
    }

    void PrintValue( int nValue ) {
        if (ContainsValue( nValue )) {
            std::cout << "value = " << nValue << " - count = "  << mHist[nValue] << std::endl;
        } else {
            std::cout << "value = " << nValue << " - count = 0" <<                  std::endl;
        }
    }

    void PrintHist() {
        for (MapIter it = mHist.begin(); it != mHist.end(); it++) {
            PrintValue( (*it).first );
        }
    }

private:
    TupleStream ConvertToVector() {
        TupleStream vResult;
        for (MapIter it = mHist.begin(); it != mHist.end(); it++) {
            vResult.push_back( { (*it).first, (*it).second } );
        }
        return vResult;
    }

public:
    TupleStream GetStats1() {
        TupleStream vResult = ConvertToVector();
        std::sort( vResult.begin(), vResult.end(), []( TupleType a, TupleType b ) { return a.scd > b.scd; } );
        return vResult;
    }

// ----- PART 2

    std::vector<TupleType> GetStats2() {
        std::vector<TupleType> vResult = ConvertToVector();
        std::sort( vResult.begin(), vResult.end(), []( TupleType a, TupleType b ) { return a.scd < b.scd; } );
        return vResult;
    }
};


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
    cHist hist1;
    hist1.Init();
    for (int i = 0; i < (int)inputData.size(); i++) {
        hist1.AddValue( inputData[i] );
    }
//    hist1.PrintHist();

    TupleStream vStats1 = hist1.GetStats1();

    std::cout << "counts for part 1: " << vStats1[0].scd << ", " << vStats1[1].scd << ", " << vStats1[2].scd << std::endl;
    int nAnswer1 = vStats1[0].fst * vStats1[1].fst * vStats1[2].fst;

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << nAnswer1 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here
    cHist hist2;
    hist2.Init();
    for (int i = 0; i < (int)inputData.size(); i++) {
        hist2.AddValue( inputData[i] );
    }
//    hist2.PrintHist();

    TupleStream vStats2 = hist2.GetStats2();

    std::cout << "counts for part 2: " << vStats2[0].scd << ", " << vStats2[1].scd << ", " << vStats2[2].scd << std::endl;
    int nAnswer2 = vStats2[0].fst * vStats2[1].fst * vStats2[2].fst;

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << nAnswer2 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
