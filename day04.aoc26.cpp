// AoC 2026 - Day 04 - Perilous Pier
// =================================

// date:  2026-12-04
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day04"          // <<===== adapt to day nr of AoC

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

// the data consists of a list of strings
typedef std::string DatumType;
typedef std::vector<DatumType> DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
    DatumType cDatum;

    cDatum = "rgbrgbrgbr"; dData.push_back( cDatum );
    cDatum = "?rv"       ; dData.push_back( cDatum );
    cDatum = "o??v???y"  ; dData.push_back( cDatum );
    cDatum = "??bg?v??"  ; dData.push_back( cDatum );
    cDatum = "??b?????"  ; dData.push_back( cDatum );
    cDatum = "???"       ; dData.push_back( cDatum );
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

// returns true if string s contains (one or more) question marks
bool ContainsQM( std::string &s ) {
    return s.find( '?', 0 ) != s.npos;
}

// creates and returns a list (std::vector) if indices where
// question marks are located in s
std::vector<int> GetQMIndices( std::string &s ) {
    std::vector<int> vIndices;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '?') {
            vIndices.push_back( i );
        }
    }
    return vIndices;
}

// Attempts to match sToMatch with sMain at nIndex.
// Returns true upon full match or partial match + sMain end of string
bool StringMatch1( std::string sMain, std::string sToMatch, int nIndex ) {
    bool bMatched = true;
    for (int i = 0; i < (int)sToMatch.length() && i + nIndex < (int)sMain.length() && bMatched; i++) {
        bMatched = (sMain[i + nIndex] == sToMatch[i]);
    }
    return bMatched;
}

// returns the length of the shortest token that represent cyclicity for s
int GetShortestToken1( std::string &s ) {
    int nAnswer = -1;
    // start with a substring of length 1, and see if it matches. If not, attempt a substring of
    // length 2, then 3 etc. Exit loop if answer found.
    for (int i = 0; i < (int)s.length() && nAnswer < 0; i++) {
        // create substring to attempt match
        std::string sToMatch;
        for (int j = 0; j <= i; j++) {
            sToMatch.append( 1, s[j] );
        }
        // attempt to match substring to the remainder of the token
        bool bMatch = true;
        for (int j = 1 * sToMatch.length(); j < (int)s.length() && bMatch; j += sToMatch.length()) {
            bMatch = StringMatch1( s, sToMatch, j );
        }
        if (bMatch) {
            nAnswer = sToMatch.length();
        }
    }
    return nAnswer;
}

#include <set>

// obtain a vector of unique chars from s
std::string GetUniqueColors( std::string &s ) {
    std::set<char> resultSet;
    for (int i = 0; i < (int)s.length(); i++) {
        resultSet.insert( s[i] );
    }
    std::string sResult;
    for (auto c : resultSet) {
        sResult.append( 1, c );
    }
    return sResult;
}

// returns Cartesian product of string sets a and b
void VectorProduct( std::vector<std::string> &a, std::vector<std::string> &b ) {
    std::vector<std::string> tmp;
    for (int i = 0; i < (int)a.size(); i++) {
        for (int j = 0; j < (int)b.size(); j++) {
            std::string sAux;
            sAux.append( a[i] );
            sAux.append( b[j] );
            tmp.push_back( sAux );
        }
    }
    a = tmp;
}

// returns all permutations of length nLen using sChars in a vector of strings
std::vector<std::string> GetPermuations( std::string &sChars, int nLen ) {
    std::vector<std::string> vBasis, vResult;
    if (nLen <= 0) {
        std::cout << "ERROR: GetPermutations() --> can't handle length of 0 or less!" << std::endl;
    } else {
        for (auto c : sChars) {
            std::string sAux;
            sAux.append( 1, c );
            vBasis.push_back( sAux );
        }
        vResult = vBasis;
        // if nLen == 1, vBasis is returned
        // if nLen > 1, vector product is called
        for (int i = 1; i < nLen; i++) {
            VectorProduct( vResult, vBasis );
        }
    }
    return vResult;
}

// use the permuation string sPerm to fill in the question marks in sWithQMs, where the question marks
// are indexed using vIndices
std::string ApplyPermutation( std::string &sWithQMs, std::vector<int> &vIndices, std::string &sPerm ) {
    std::string sResult = sWithQMs;
    for (int i = 0; i < (int)vIndices.size(); i++) {
        int &curIndex = vIndices[i];
        sResult[curIndex] = sPerm[i];
    }
    return sResult;
}

// look for the smallest number of characters that leads to cyclic generation of sBC.
// Either sBC has no question marks and you can call GetShortestToken() on it,
// or sBC has question marks, and you fill these in using all permutations possible
// (and call GetShortestToken() on the filled in version)
int ProcessBarCode( std::string &sBC ) {
    int nAnswer = -1;
    if (!ContainsQM( sBC )) {
        nAnswer = GetShortestToken1( sBC );
    } else {
        std::string sUnique = GetUniqueColors( sBC );
        std::vector<int> vIndices = GetQMIndices( sBC );
        std::vector<std::string> vPermutations = GetPermuations( sUnique, (int)vIndices.size() );
        // check on all permutations and collect the minimal cycle case
        nAnswer = (int)sBC.length();
        for (int i = 0; i < (int)vPermutations.size(); i++) {
            std::string sPermApplied = ApplyPermutation( sBC, vIndices, vPermutations[i] );
            int nLocalAnswer = GetShortestToken1( sPermApplied );
            if (nLocalAnswer < nAnswer) {
                nAnswer = nLocalAnswer;
            }
        }
    }
    return nAnswer;
}

// ----- PART 2

// Attempts to match sToMatch with sMain at nIndex.
// Returns true upon full match or partial match + sMain end of string
// Note that any character in one string matches a question mark in the other (and the other way around)
bool StringMatch2( std::string sMain, std::string sToMatch, int nIndex ) {
    bool bMatched = true;
    for (int i = 0; i < (int)sToMatch.length() && i + nIndex < (int)sMain.length() && bMatched; i++) {
        bMatched = (
            sMain[   i + nIndex] == '?' ||
            sToMatch[i         ] == '?' ||
            sMain[   i + nIndex] == sToMatch[i]
        );
    }
    return bMatched;
}

// returns the length of the shortest token that represent cyclicity for s
int GetShortestToken2( std::string &s ) {
    int nAnswer = -1;
    // start with a substring of length 1, and see if it matches. If not, attempt a substring of
    // length +1, then +2 etc. Exit loop if answer found.

    // NOTE: I chose start value 6 here, since the first 5 characters of the input data are
    //       question marks
    for (int i = 6; i < (int)s.length() && nAnswer < 0; i++) {
        // create substring to attempt match
        std::string sToMatch;
        for (int j = 0; j <= i; j++) {
            sToMatch.append( 1, s[j] );
        }
        // attempt to match substring to the remainder of the token
        bool bMatch = true;
        for (int j = sToMatch.length(); j < (int)s.length() && bMatch; j += sToMatch.length()) {
            bMatch = StringMatch2( s, sToMatch, j );
        }
        if (bMatch) {
            nAnswer = sToMatch.length();
        }
    }
    return nAnswer;
}

// Combines all input datums to one large string (as per puzzle instruction)
std::string CreateLargeToken( DataStream &inputData ) {
    std::string sResult;
    for (int i = 0; i < (int)inputData.size(); i++) {
        sResult.append( inputData[i] );
    }
    return sResult;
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

    int nAnswer1 = 0;
    for (int i = 0; i < (int)inputData.size(); i++) {
        int nLocalAnswer = ProcessBarCode( inputData[i] );
//        std::cout << "Datum = " << inputData[i] << " --> shortest cyclicity = " << nLocalAnswer << std::endl;
        nAnswer1 += nLocalAnswer;
    }

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << nAnswer1 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here

    std::string sLargeToken = CreateLargeToken( inputData );
//    std::cout << "combined token = " << std::endl << sLargeToken << std::endl << std::endl;
    int nAnswer2 = GetShortestToken2( sLargeToken );

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << nAnswer2 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
