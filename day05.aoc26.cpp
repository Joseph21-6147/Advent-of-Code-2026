// AoC 2026 - Day 05 - Rythmic Factory
// ===================================

// date:  2026-12-05
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day05"          // <<===== adapt to day nr of AoC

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

// the data consists of a list of buttons having a type and possibly one or two values
#define UKN      -1   // unknown (yet)
#define APP       0   // append (or replace with) value
#define MUL       1   // multiply with value
#define DIV       2   // divide by value
#define REP       3   // replace fst value by scd value
#define OCT       4   // transform screen to octal representation
#define BCK       5   // backspace

#define NOTUSED  -1   // for values

typedef struct {
    int type = UKN;
    int val1 = NOTUSED, val2 = NOTUSED;
} DatumType;
typedef std::vector<DatumType> DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
    DatumType cDatum;

    cDatum = { APP,       9, NOTUSED }; dData.push_back( cDatum );    //    [9]
    cDatum = { MUL,       9, NOTUSED }; dData.push_back( cDatum );    //    [*9]
    cDatum = { DIV,       2, NOTUSED }; dData.push_back( cDatum );    //    [/2]
    cDatum = { REP,       1,       9 }; dData.push_back( cDatum );    //    [1->9]
    cDatum = { OCT, NOTUSED, NOTUSED }; dData.push_back( cDatum );    //    [oct]
    cDatum = { BCK, NOTUSED, NOTUSED }; dData.push_back( cDatum );    //    [bksp]
}

// file input - this function reads text file content one line at a time - adapt code to match your need for line parsing!
void ReadInputData( const std::string sFileName, DataStream &vData ) {

    std::ifstream dataFileStream( sFileName );
    vData.clear();
    std::string sLine;
    while (getline( dataFileStream, sLine )) {
        while (!sLine.empty()) {
            std::string sButton = get_token_dlmtd( " ", sLine );
            std::string sRemove = get_token_sized( 1, sButton );  // remove leading '['
            DatumType cDatum;
            if (sButton[0] == 'o') {
                cDatum.type = OCT; cDatum.val1 = cDatum.val2 = NOTUSED;
            } else
            if (sButton[0] == 'b') {
                cDatum.type = BCK; cDatum.val1 = cDatum.val2 = NOTUSED;
            } else
            if (sButton[0] == '*') {
                std::string sRemove = get_token_sized( 1, sButton );  // remove '*'
                std::string sDigit = get_token_dlmtd( "]", sButton );
                cDatum.type = MUL; cDatum.val1 = stoi( sDigit ); cDatum.val2 = NOTUSED;
            } else
            if (sButton[0] == '/') {
                std::string sRemove = get_token_sized( 1, sButton );  // remove '/'
                std::string sDigit = get_token_dlmtd( "]", sButton );
                cDatum.type = DIV; cDatum.val1 = stoi( sDigit ); cDatum.val2 = NOTUSED;
            } else if (std::isdigit( sButton[0] )) {
                std::string sDigit = get_token_sized( 1, sButton );
                if (sButton[0] == ']') {
                    cDatum.type = APP; cDatum.val1 = stoi( sDigit ); cDatum.val2 = NOTUSED;
                } else
                if (sButton[0] == '-') {
                    std::string sRemove = get_token_sized( 2, sButton );  // remove '->'
                    std::string sDigit2 = get_token_dlmtd( "]", sButton );
                    cDatum.type = REP; cDatum.val1 = stoi( sDigit ); cDatum.val2 = stoi( sDigit2 );
                } else {
                    std::cout << "ERROR: ReadInputData() --> button parsing going wrong 1" << sButton << std::endl;
                }
            } else {
                std::cout << "ERROR: ReadInputData() --> button parsing going wrong 2" << sButton << std::endl;
            }
            vData.push_back( cDatum );
        }
    }
    dataFileStream.close();
}

void GetData_TEST(   DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.test.txt"   ); ReadInputData( sInputFile, dData ); }
void GetData_PUZZLE( DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.puzzle.txt" ); ReadInputData( sInputFile, dData ); }

// ==========   CONSOLE OUTPUT FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions

// output to console for testing
void PrintDatum( DatumType &iData, bool bEndline = true ) {
    // define your datum printing code here
    switch (iData.type) {
        case UKN: std::cout << "ERROR" ; break;
        case OCT: std::cout << "[oct]" ; break;
        case BCK: std::cout << "[bksp]"; break;
        case APP: std::cout << "["  << iData.val1 << "]"; break;
        case MUL: std::cout << "[*" << iData.val1 << "]"; break;
        case DIV: std::cout << "[/" << iData.val1 << "]"; break;
        case REP: std::cout << "["  << iData.val1 << "->" << iData.val2 << "]"; break;
    }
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

class cDisplay {
private:
    int value = 0;

    void PushAPP( int val ) {
        if (value == 0) {
            value = val;
        } else {
            value *= 10;
            value += val;
        }
    }

    void PushMUL( int val ) { value *= val; }
    void PushDIV( int val ) { value /= val; }

    void PushBCK() { value /= 10; }

    void PushREP( int val1, int val2 ) {
        std::string sAux = to_string( value );
        char cToReplace = char( val1 + '0');
        char cReplaceBy = char( val2 + '0');
        for (int i = 0; i < (int)sAux.length(); i++) {
            if (sAux[i] == cToReplace) {
                sAux[i] = cReplaceBy;
            }
        }
        value = stoi( sAux );
    }

    void PushOCT() {
        std::string sOctal = "";
        int nTmp = value;
        while (nTmp > 0) {
            int nRemainder = nTmp % 8;
            nTmp /= 8;
            std::string sInsert = to_string( nRemainder );
            sInsert.append( sOctal );
            sOctal = sInsert;
        }
        value = sOctal.empty() ? 0 : stoi( sOctal );
    }

public:
    int GetValue() { return value; }

    void Set( int nVal ) { value = nVal; }

    void Reset() { Set( 0 ); }

    void PushButton( DatumType button ) {
        switch (button.type) {
            case UKN: std::cout << "ERROR: cDisplay::PushButton() --> can't handle unknown button type" << std::endl; break;
            case OCT: PushOCT();                           break;
            case BCK: PushBCK();                           break;
            case APP: PushAPP( button.val1 );              break;
            case MUL: PushMUL( button.val1 );              break;
            case DIV: PushDIV( button.val1 );              break;
            case REP: PushREP( button.val1, button.val2 ); break;
            default: std::cout << "ERROR: cDisplay::PushButton() --> illegal button type encountered: " << button.type << std::endl; break;
        }
    }
};

typedef std::vector<int> PermType;
typedef std::vector<std::vector<int>> PermStream;

// creates the cartesian product of Permuation Streams a and b, and returns it in a
void VectorProduct( PermStream &a, PermStream &b ) {
    PermStream tmp;
    for (int i = 0; i < (int)a.size(); i++) {
        for (int j = 0; j < (int)b.size(); j++) {
            PermType vAux;
            for (auto e : a[i]) { vAux.push_back( e ); }
            for (auto e : b[j]) { vAux.push_back( e ); }
            tmp.push_back( vAux );
        }
    }
    a = tmp;
}

// creates a list (stream) of all permutations allowing nrPushes on nrButtons
PermStream GetPermutations( int nrPushes, int nrButtons ) {
    PermStream vBasis, vResult;
    if (nrPushes <= 0) {
        std::cout << "ERROR: GetPermutations() --> can't handle length 0 or less pushes!" << std::endl;
    } else {
        for (int i = 0; i < nrButtons; i++) {
            std::vector<int> vAux = { i };
            vBasis.push_back( vAux );
        }
        vResult = vBasis;
        for (int i = 1; i < nrPushes; i++) {
            VectorProduct( vResult, vBasis );
        }
    }
    return vResult;
}

// for testing
void PrintPermutation( PermType &p ) {
    std::cout << "{";
    for (int i = 0; i < (int)p.size(); i++) {
        std::cout << p[i];
        if (i < (int)p.size() - 1) {
            std::cout << ",";
        }
    }
    std::cout << "}";
}

// for testing
void PrintPermutations( PermStream &ps ) {
    for (auto e : ps) {
        PrintPermutation( e );
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

// ----- PART 2

/* Proposed algorithm

    // start with 0
    put 0 in global result set
    put 0 in queue to process

    while queue to process not empty {

        serve next value
        for all possible buttons  {
            apply the button on current value
            if result value >= 10000
                // ignore - this is out of bounds of puzzle
            else
            if result is already in result set
                // dead end branch - do nothing
            else {
                put result value in global result set
                put result value in queue to process
            }
        }
    }
 */

#include <set>
#include <deque>

// returns true if resultSet contains value nValue
bool Contains( std::set<int> resultSet, int nValue ) {
    return resultSet.find( nValue ) != resultSet.end();
}

std::set<int> GetResultSet( DataStream &vButtons ) {
    cDisplay disp;
    std::set<int> resultSet;
    std::deque<int> processQ;

    // start with 0, put it in global result set and in queue to process
    disp.Set( 0 );
    resultSet.insert(   0 );
    processQ.push_back( 0 );

    while (!processQ.empty()) {

        // get next value to process from queue
        int curValue = processQ.front();
        processQ.pop_front();

        // iterate all possible buttons
        for (int i = 0; i < (int)vButtons.size(); i++) {
            DatumType &curButton = vButtons[i];

            // apply the button on the current value
            disp.Set( curValue );
            disp.PushButton( curButton );
            int newValue = disp.GetValue();
            // check on result to contain more than 4 digits
            if (newValue > 9999) {
                // ignore it like the button was not pushed
            } else if (Contains( resultSet, newValue )) {
                // if the result is already in the result set --> dead branch
            } else {
                // store result and enqueue it for further processing
                resultSet.insert( newValue );
                processQ.push_back( newValue );
            }
        }
    }
    return resultSet;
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
    cDisplay myDisplay;

    // create a list of all permutations for 3 button pushes on any button
    PermStream myPS = GetPermutations( 3, (int)inputData.size() );
//    PrintPermutations( myPS );

    // start with putting 0 in the answerSet
    std::set<int> answerSet;
    answerSet.insert( myDisplay.GetValue() );


    for (int i = 0; i < (int)myPS.size(); i++) {
        myDisplay.Reset();
        PermType &curPerm = myPS[i];
        for (int j = 0; j < (int)curPerm.size(); j++) {
            myDisplay.PushButton( inputData[curPerm[j]] );
            answerSet.insert( myDisplay.GetValue() );
        }
    }

    int nAnswer1 = 0;
    for (auto elt : answerSet) {
//        std::cout << elt << std::endl;
        nAnswer1 += elt;
    }

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << nAnswer1 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here
    std::set<int> uniqueValues = GetResultSet( inputData );
    int nAnswer2 = 0;
    for (auto elt : uniqueValues) {
//        std::cout << elt << std::endl;
        nAnswer2 += elt;
    }

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << nAnswer2 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
