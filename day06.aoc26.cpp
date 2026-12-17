// AoC 2026 - Day 06 - Obscured Airfield (2nd attempt)
// ===================================================

// date:  2026-12-17
// by:    Joseph21 (Joseph21-6147)

#define DAY_STRING  "day06"          // <<===== adapt to day nr of AoC

#include <iostream>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <vector>

#include <set>

#include "../flcTimer.h"
#include "../parse_functions.h"
#include "my_utility.h"

#include "vector_types.h"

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

// the data consists of a light (ID) connected to other lights (IDs)
typedef struct {
    int nID;
    std::vector<int> vConnected;
} DatumType;
typedef std::vector<DatumType> DataStream;

// ==========   INPUT DATA FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions


// hardcoded input - just to get the solution tested
void GetData_EXAMPLE( DataStream &dData ) {

    // hard code your examples here - use the same data for your test input file
    DatumType cDatum;

    cDatum = { 7, { 8 }      }; dData.push_back( cDatum );
    cDatum = { 6, { 9, 8 }   }; dData.push_back( cDatum );
    cDatum = { 1, { 4, 6 }   }; dData.push_back( cDatum );
    cDatum = { 5, { 7, 6, 2} }; dData.push_back( cDatum );
    cDatum = { 9, { 2, 4 }   }; dData.push_back( cDatum );
    cDatum = { 3, { 1 }      }; dData.push_back( cDatum );
    cDatum = { 8, { 3 }      }; dData.push_back( cDatum );
}

// file input - this function reads text file content one line at a time - adapt code to match your need for line parsing!
void ReadInputData( const std::string sFileName, DataStream &vData ) {

    std::ifstream dataFileStream( sFileName );
    vData.clear();
    std::string sLine;
    while (getline( dataFileStream, sLine )) {
        std::string sID = get_token_dlmtd( "-", sLine );
        std::vector<int> vOthers;
        while (sLine.length() > 0) {
            std::string sOther = get_token_dlmtd( ",", sLine );
            vOthers.push_back( stoi( sOther ));
        }
        DatumType cDatum = { stoi( sID ), vOthers };
        vData.push_back( cDatum );
    }
    dataFileStream.close();
}

void GetData_TEST(   DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.test.txt"   ); ReadInputData( sInputFile, dData ); }
void GetData_PUZZLE( DataStream &dData ) { std::string sInputFile = DAY_STRING; sInputFile.append( ".input.puzzle.txt" ); ReadInputData( sInputFile, dData ); }

// ==========   CONSOLE OUTPUT FUNCTIONS          <<===== adapt to match DatumType and DataStream definitions

// output to console for testing
void PrintDatum( DatumType &iData, bool bEndline = true ) {
    // define your datum printing code here
    std::cout << "ID: " << iData.nID << " ";
    std::cout << "neighbours: ";
    for (int i = 0; i < (int)iData.vConnected.size(); i++) {
        std::cout << iData.vConnected[i] << ", ";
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

// in the assembly of the grid I use a std::set of connections
typedef struct sConnection {
    int fm, to;

    // need "<" operator to be able to apply this type in a std::set
    bool operator < (const sConnection &rhs ) const {
        return ( this->to <  rhs.to) ||
               ((this->to == rhs.to) && (this->fm < rhs.fm));
    }
} ConnType;

// the neighbours are identified by their nID values
typedef struct sGridNode {
    int nID;
    vi2d pos;
    std::set<int> nghbs;
} NodeType;
typedef std::vector<NodeType> NodeStream;
typedef std::vector<NodeStream> GridType;

// returns the number of neighbours for node n
int GetNrNghbs( NodeType &n ) {
    return n.nghbs.size();
}

// turn the neighbour std::set of n into a vector
std::vector<int> GetNghbVector( NodeType &n ) {
    std::vector<int> vResult;
    for (auto &e : n.nghbs) {
        vResult.push_back( e );
    }
    return vResult;
}

void PrintNode( NodeType &n ) {
    std::cout << "ID: " << n.nID << ", ";
    std::cout << "pos: " << n.pos.ToString() << ", neighbours: ";
    for (auto &c : n.nghbs) {
        std::cout << c << ", ";
    }
    std::cout << std::endl;
}

void PrintNodeStream( NodeStream &ns ) {
    for (int i = 0; i < (int)ns.size(); i++) {
        PrintNode( ns[i] );
    }
}

void PrintGrid( GridType &g ) {
    for (int i = 0; i < (int)g.size(); i++) {
        PrintNodeStream( g[i] );
    }
}

// returns the index (into vNodes) of the node with id nID
int GetNodeIndexOnID( NodeStream &vNodes, int nID ) {
    int nResult = -1;
    for (int i = 0; i < (int)vNodes.size() && nResult < 0; i++) {
        if (vNodes[i].nID == nID) {
            nResult = i;
        }
    }
    return nResult;
}

// returns the index (into vNodes) of the node with position pos
int GetNodeIndexOnPos( NodeStream &vNodes, vi2d &pos ) {
    int nResult = -1;
    for (int i = 0; i < (int)vNodes.size() && nResult < 0; i++) {
        if (vNodes[i].pos == pos) {
            nResult = i;
        }
    }
    return nResult;
}

// returns true if node n has nNghbId in its neighbours set
bool HasNeighbour( NodeType &n, int nNghbId ) {
    bool bFound = false;
    std::vector<int> vAuxResult = GetNghbVector( n );
    for (int i = 0; i < (int)vAuxResult.size() && !bFound; i++) {
        bFound = vAuxResult[i] == nNghbId;
    }
    return bFound;
}

// returns true if the coordinates of n are not equal to (-1, -1)
bool HasKnownCoords( NodeType &n ) {
    return (n.pos.x >= 0 && n.pos.y >= 0);
}

// returns the one neighbour index (into vNodes) where the node indexed
// has both nID1 and nID2 as neighbours AND
// has unknown coordinates
int GetNodeIndexOnKnownNeighbours( NodeStream &vNodes, int nID1, int nID2 ) {
    std::vector<int> vTempResult;
    for (int i = 0; i < (int)vNodes.size(); i++) {
        if (HasNeighbour( vNodes[i], nID1 ) && HasNeighbour( vNodes[i], nID2 )) {
            vTempResult.push_back( i );
        }
    }
    int nIndex = -1;
    for (int i = 0; i < (int)vTempResult.size() && nIndex < 0; i++) {
        if (!HasKnownCoords( vNodes[vTempResult[i]] )) {
            nIndex = vTempResult[i];
        }
    }
    return nIndex;
}

// Create a grid of nodes from input data
// 1    start with a stream of nodes, just populating the neighbour and ID data
// 2a   choose one corner point as the upper left corner,
// 2b-e build the outer boundaries of the grid from there
// 3    fill in the cells for which the coordinates are not known yet, using two cells (up and left)
//      for which the coordinates ARE already known
// 4    having worked the coords for all cells, print it in grid structure
GridType CreateGridFromInputData( DataStream &inputData ) {
    GridType resultGrid;

    // obtain all unique light ID's and all unique connections between two lights
    std::set<int> uniqueIDs;
    std::set<ConnType> uniqueConns;
    for (int i = 0; i < (int)inputData.size(); i++) {
        DatumType &curDatum = inputData[i];
        uniqueIDs.insert( curDatum.nID );
        for (auto e : curDatum.vConnected) {
            uniqueIDs.insert( e );
            uniqueConns.insert( { curDatum.nID, e } );
            uniqueConns.insert( { e, curDatum.nID } );
        }
    }
    // create a NodeStream out of the set of unique ID's
    NodeStream allNodes;
    for (auto &e : uniqueIDs) {
        NodeType newNode = { e, vi2d( -1, -1 ), {} };
        allNodes.push_back( newNode );
    }
    // add connections to each node
    for (auto &c : uniqueConns) {
        int fmIndex = GetNodeIndexOnID( allNodes, c.fm );
        allNodes[fmIndex].nghbs.insert( c.to );
        int toIndex = GetNodeIndexOnID( allNodes, c.to );
        allNodes[toIndex].nghbs.insert( c.fm );
    }
    uniqueConns.clear();
    uniqueIDs.clear();

    // find first node that has 2 neighbours, and assume it to be the upper left
    // corner point of the grid - so give it coords (0, 0)
    int nULindex = -1, nLLindex = -1, nURindex = -1, nLRindex = -1;
    for (int i = 0; i < (int)allNodes.size() && nULindex < 0; i++) {
        if (GetNrNghbs( allNodes[i] ) == 2) {
            nULindex = i;
        }
    }
    NodeType &ulCorner = allNodes[nULindex];
    ulCorner.pos = vi2d( 0, 0 );

    // assume the first neighbour of the upper left corner point is downwards and the second is right
    std::vector<int> vNghbrs = GetNghbVector( ulCorner );
    int nNghbDnIx = GetNodeIndexOnID( allNodes, vNghbrs[0] );
    int nNghbRtIx = GetNodeIndexOnID( allNodes, vNghbrs[1] );
    if (nNghbDnIx < 0 || nNghbRtIx < 0) {
        std::cout << "ERROR: CreateGridFromInputData() --> error in locating UL corner neighbours" << std::endl;
    }

    // LEFT COLUMN - I have a curNode, and a previous node
    // ===========
    int nPrevIndexL = nULindex;
    int nCurIndexL  = nNghbDnIx;

    bool bSeriesFinished = false;
    do {
        // for easy addressing
        NodeType &prevNodeL = allNodes[nPrevIndexL];
        NodeType &curNodeL  = allNodes[nCurIndexL];

        // set the coordinates for curNode
        curNodeL.pos.x = prevNodeL.pos.x;
        curNodeL.pos.y = prevNodeL.pos.y + 1;
        // curNode has either two or three neighbours
        //   if 2, then it's the lower left corner node
        //   if 3, it's just the next border node
        if (GetNrNghbs( curNodeL ) == 3) {
            // determine the ID of the next border or corner node
            std::vector<int> curNghbrs = GetNghbVector( curNodeL );
            int nNextIDindex = -1;
            for (int i = 0; i < (int)curNghbrs.size() && nNextIDindex < 0; i++) {
                // look for the neighbour ID that is a border or corner node,
                // and that is not the prev ID
                if (curNghbrs[i] != prevNodeL.nID) {
                    int nNghbIx = GetNodeIndexOnID( allNodes, curNghbrs[i] );
                    if (GetNrNghbs( allNodes[nNghbIx] ) < 4) {
                        nNextIDindex = nNghbIx;
                    }
                }
            }
            if (nNextIDindex < 0) {
                std::cout << "ERROR: CreateGridFromInputData() --> error in locating next left border neighbour" << std::endl;
            } else {
                nPrevIndexL = nCurIndexL;
                nCurIndexL  = nNextIDindex;
            }
        } else if (GetNrNghbs( curNodeL ) == 2) {
            nLLindex = nCurIndexL;
            bSeriesFinished = true;
        }
    } while (!bSeriesFinished);

    // UPPER ROW - I have a curNode, and a previous node
    // =========
    int nPrevIndexU = nULindex;
    int nCurIndexU  = nNghbRtIx;

    bSeriesFinished = false;
    do {
        // for easy addressing
        NodeType &prevNodeU = allNodes[nPrevIndexU];
        NodeType &curNodeU  = allNodes[nCurIndexU];

        // set the coordinates for curNode
        curNodeU.pos.x = prevNodeU.pos.x + 1;
        curNodeU.pos.y = prevNodeU.pos.y;
        // curNode has either two or three neighbours
        //   if 2, then it's the upper right corner node
        //   if 3, it's just the next border node
        if (GetNrNghbs( curNodeU ) == 3) {
            // determine the ID of the next border or corner node
            std::vector<int> curNghbrs = GetNghbVector( curNodeU );
            int nNextIDindex = -1;
            for (int i = 0; i < (int)curNghbrs.size() && nNextIDindex < 0; i++) {
                // look for the neighbour ID that is a border or corner node,
                // and that is not the prev ID
                if (curNghbrs[i] != prevNodeU.nID) {
                    int nNghbIx = GetNodeIndexOnID( allNodes, curNghbrs[i] );
                    if (GetNrNghbs( allNodes[nNghbIx] ) < 4) {
                        nNextIDindex = nNghbIx;
                    }
                }
            }
            if (nNextIDindex < 0) {
                std::cout << "ERROR: CreateGridFromInputData() --> error in locating next upper border neighbour" << std::endl;
            } else {
                nPrevIndexU = nCurIndexU;
                nCurIndexU  = nNextIDindex;
            }
        } else if (GetNrNghbs( curNodeU ) == 2) {
            nURindex = nCurIndexU;
            bSeriesFinished = true;
        }
    } while (!bSeriesFinished);


    // RIGHT COLUMN - I have a curNode, and a previous node
    // ============

    int nPrevIndexR = nURindex;
    // find the ID of the down going neighbour for the upper right corner
    int nDownGoingIx = -1;
    std::vector<int> prevNghbrs = GetNghbVector( allNodes[nPrevIndexR] );
    for (int i = 0; i < (int)prevNghbrs.size() && nDownGoingIx < 0; i++) {
        int nPrevNghbrIndex = GetNodeIndexOnID( allNodes, prevNghbrs[i] );
        if (allNodes[nPrevNghbrIndex].pos == vi2d( -1, -1 )) {
            nDownGoingIx = nPrevNghbrIndex;
        }
    }
    if (nDownGoingIx < 0) {
        std::cout << "ERROR: CreateGridFromInputData() --> could not locate neighbour of UR corner point" << std::endl;
    }

    int nCurIndexR = nDownGoingIx;

    bSeriesFinished = false;
    do {

        // for easy addressing
        NodeType &prevNodeR = allNodes[nPrevIndexR];
        NodeType &curNodeR  = allNodes[nCurIndexR];

        // set the coordinates for curNode
        curNodeR.pos.x = prevNodeR.pos.x;
        curNodeR.pos.y = prevNodeR.pos.y + 1;
        // curNode has either two or three neighbours
        //   if 2, then it's the lower right corner node
        //   if 3, it's just the next border node
        if (GetNrNghbs( curNodeR ) == 3) {
            // determine the ID of the next border or corner node
            std::vector<int> curNghbrs = GetNghbVector( curNodeR );
            int nNextIDindex = -1;
            for (int i = 0; i < (int)curNghbrs.size() && nNextIDindex < 0; i++) {
                // look for the neighbour ID that is a border or corner node,
                // and that is not the prev ID
                if (curNghbrs[i] != prevNodeR.nID) {
                    int nNghbIx = GetNodeIndexOnID( allNodes, curNghbrs[i] );
                    if (GetNrNghbs( allNodes[nNghbIx] ) < 4) {
                        nNextIDindex = nNghbIx;
                    }
                }
            }
            if (nNextIDindex < 0) {
                std::cout << "ERROR: CreateGridFromInputData() --> error in locating next right border neighbour" << std::endl;
            } else {
                nPrevIndexR = nCurIndexR;
                nCurIndexR  = nNextIDindex;
            }
        } else if (GetNrNghbs( curNodeR ) == 2) {
            nLRindex = nCurIndexR;
            bSeriesFinished = true;
        }
    } while (!bSeriesFinished);


    // DOWN ROW - I have a curNode, and a previous node
    // ========

    int nPrevIndexD = nLLindex;
    // find the ID of the right going neighbour from the lower left corner
    int nRightGoingIx = -1;
    prevNghbrs = GetNghbVector( allNodes[nPrevIndexD] );
    for (int i = 0; i < (int)prevNghbrs.size() && nRightGoingIx < 0; i++) {
        int nPrevNghbrIndex = GetNodeIndexOnID( allNodes, prevNghbrs[i] );
        if (allNodes[nPrevNghbrIndex].pos == vi2d( -1, -1 )) {
            nRightGoingIx = nPrevNghbrIndex;
        }
    }
    if (nRightGoingIx < 0) {
        std::cout << "ERROR: CreateGridFromInputData() --> could not locate neighbour of LL corner point" << std::endl;
    }
    int nCurIndexD  = nRightGoingIx;

    bSeriesFinished = false;
    do {

        // for easy addressing
        NodeType &prevNodeD = allNodes[nPrevIndexD];
        NodeType &curNodeD  = allNodes[nCurIndexD];

        // set the coordinates for curNode
        curNodeD.pos.x = prevNodeD.pos.x + 1;
        curNodeD.pos.y = prevNodeD.pos.y;
        // curNode has either two or three neighbours
        //   if 2, then it's the lower right corner node
        //   if 3, it's just the next border node
        if (GetNrNghbs( curNodeD ) == 3) {
            // determine the ID of the next border or corner node
            std::vector<int> curNghbrs = GetNghbVector( curNodeD );
            int nNextIDindex = -1;
            for (int i = 0; i < (int)curNghbrs.size() && nNextIDindex < 0; i++) {
                // look for the neighbour ID that is a border or corner node,
                // and that is not the prev ID
                if (curNghbrs[i] != prevNodeD.nID) {
                    int nNghbIx = GetNodeIndexOnID( allNodes, curNghbrs[i] );
                    if (GetNrNghbs( allNodes[nNghbIx] ) < 4) {
                        nNextIDindex = nNghbIx;
                    }
                }
            }
            if (nNextIDindex < 0) {
                std::cout << "ERROR: CreateGridFromInputData() --> error in locating next lower border neighbour" << std::endl;
            } else {
                nPrevIndexD = nCurIndexD;
                nCurIndexD  = nNextIDindex;
            }
        } else if (GetNrNghbs( curNodeD ) == 2) {
            nLRindex = nCurIndexD;
            bSeriesFinished = true;
        }
    } while (!bSeriesFinished);

    // get the size of the grid by checking the maximum coordinates for the corner points
    int nMaxX = -1, nMaxY = -1;
    for (int i = 0; i < (int)allNodes.size(); i++) {
        if (GetNrNghbs( allNodes[i] ) == 2) {
            // corner node
            if (allNodes[i].pos.x > nMaxX) nMaxX = allNodes[i].pos.x;
            if (allNodes[i].pos.y > nMaxY) nMaxY = allNodes[i].pos.y;
        }
    }
    if (nMaxX != nMaxY || nMaxX <= 0) {
        std::cout << "ERROR: CreateGridFromInputData() --> could not figure out grid size..." << std::endl;
    }
    int nGridSize = nMaxX + 1;
    // Work out the grid element for which the coordinates are not yet known. Do this by using two neighbour
    // elements for which the coordinates are already determined
    for (int x = 1; x < nGridSize; x++) {
        for (int y = 1; y < nGridSize; y++) {

            vi2d  ltPos = vi2d( x - 1, y     );
            vi2d  upPos = vi2d( x    , y - 1 );
            vi2d curPos = vi2d( x    , y     );

            int nLtIx  = GetNodeIndexOnPos( allNodes, ltPos );
            int nUpIx  = GetNodeIndexOnPos( allNodes, upPos );
            int nLtID  = allNodes[nLtIx].nID;
            int nUpID  = allNodes[nUpIx].nID;
            int nCurIx = GetNodeIndexOnKnownNeighbours( allNodes, nLtID, nUpID );
            if (!HasKnownCoords( allNodes[nLtIx] )) {
                std::cout << "ERROR: CreateGridFromInputData() --> left pos has unknown coordinates..." << std::endl;
            }
            if (!HasKnownCoords( allNodes[nUpIx] )) {
                std::cout << "ERROR: CreateGridFromInputData() --> up pos has unknown coordinates..." << std::endl;
            }
            if (nCurIx >= 0) {
                allNodes[nCurIx].pos = curPos;
            }
        }
    }

    // Having filled in all coordinates, now assemble the grid from the NodeStream data
    for (int y = 0; y < nGridSize; y++) {
        NodeStream gridRow;
        for (int x = 0; x < nGridSize; x++) {
            vi2d curPos = vi2d( x, y );
            int curIndex = GetNodeIndexOnPos( allNodes, curPos );
            gridRow.push_back( allNodes[curIndex] );
        }
        resultGrid.push_back( gridRow );
    }

    return resultGrid;
}

// ----- PART 2

// Print the grid as a large table, and use that table to solve part 2
void PrintGrid2( GridType &g ) {
    for (int y = 0; y < (int)g.size(); y++) {
        for (int x = 0; x < (int)g[0].size(); x++) {
            std:: cout << StringAlignedC( g[y][x].nID, 6 ) << " ";
        }
        std::cout << std::endl;
    }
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

    GridType grid = CreateGridFromInputData( inputData );
//    PrintGrid( grid );
    int midPoint = grid.size() / 2;
    int nAnswer1 = grid[midPoint][midPoint].nID;

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 1: " << nAnswer1 << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 1 - solving puzzle part 1: " );   // =========================^^^^^vvvvv

    inputData = part2Data; // get fresh untouched copy of input data

    // part 2 code here
    PrintGrid2( grid );

    std::cout << std::endl << "Answer to " << DAY_STRING << " part 2: " << std::endl << std::endl;

/* ========== */   tmr.TimeReport( "    Timing 2 - solving puzzle part 2: " );   // ==============================^^^^^

    return 0;
}
