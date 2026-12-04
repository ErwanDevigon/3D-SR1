/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/


#include "st3DSR1Node.h"
#include "vector3d.h"
#include "st3dsr1compute.h"

#include <maya/MPlug.h>
#include <maya/MDataBlock.h>
#include <maya/MDataHandle.h>
#include <maya/MGlobal.h>
#include <cmath>
#include <vector>
#include <wx/string.h>

/*Les numeros des ids connectes entre eux sont maintenant envoyes par le serveur de licence*/
std::vector<std::vector<int> > inputIds;

/*Id du plug-in*/
MTypeId Stereo3DSR1::id(0x45454);

/*Allocation statique des objets d'input*/
MObject Stereo3DSR1::input[] = {MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject()};

/*Allocation statique des objets d'output*/
MObject Stereo3DSR1::output[] = {MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
    MObject(), MObject(), MObject(), MObject(), MObject()};

void Stereo3DSR1::initIDs() {
    inputIds.resize(26);
    inputIds[0].resize(1);
    inputIds[0][0] = 1;
    inputIds[1].resize(33);
    inputIds[1][0] = 1;
    inputIds[1][1] = 2;
    inputIds[1][2] = 3;
    inputIds[1][3] = 5;
    inputIds[1][4] = 8;
    inputIds[1][5] = 9;
    inputIds[1][6] = 10;
    inputIds[1][7] = 11;
    inputIds[1][8] = 12;
    inputIds[1][9] = 13;
    inputIds[1][10] = 14;
    inputIds[1][11] = 15;
    inputIds[1][12] = 16;
    inputIds[1][13] = 17;
    inputIds[1][14] = 18;
    inputIds[1][15] = 19;
    inputIds[1][16] = 20;
    inputIds[1][17] = 21;
    inputIds[1][18] = 22;
    inputIds[1][19] = 23;
    inputIds[1][20] = 24;
    inputIds[1][21] = 25;
    inputIds[1][22] = 27;
    inputIds[1][23] = 28;
    inputIds[1][24] = 29;
    inputIds[1][25] = 30;
    inputIds[1][26] = 31;
    inputIds[1][27] = 32;
    inputIds[1][28] = 33;
    inputIds[1][29] = 34;
    inputIds[1][30] = 35;
    inputIds[1][31] = 36;
    inputIds[1][32] = 37;
    inputIds[2].resize(34);
    inputIds[2][0] = 1;
    inputIds[2][1] = 2;
    inputIds[2][2] = 3;
    inputIds[2][3] = 4;
    inputIds[2][4] = 5;
    inputIds[2][5] = 8;
    inputIds[2][6] = 9;
    inputIds[2][7] = 10;
    inputIds[2][8] = 11;
    inputIds[2][9] = 12;
    inputIds[2][10] = 13;
    inputIds[2][11] = 14;
    inputIds[2][12] = 15;
    inputIds[2][13] = 16;
    inputIds[2][14] = 17;
    inputIds[2][15] = 18;
    inputIds[2][16] = 19;
    inputIds[2][17] = 20;
    inputIds[2][18] = 21;
    inputIds[2][19] = 22;
    inputIds[2][20] = 23;
    inputIds[2][21] = 24;
    inputIds[2][22] = 25;
    inputIds[2][23] = 27;
    inputIds[2][24] = 28;
    inputIds[2][25] = 29;
    inputIds[2][26] = 30;
    inputIds[2][27] = 31;
    inputIds[2][28] = 32;
    inputIds[2][29] = 33;
    inputIds[2][30] = 34;
    inputIds[2][31] = 35;
    inputIds[2][32] = 36;
    inputIds[2][33] = 37;
    inputIds[3].resize(34);
    inputIds[3][0] = 1;
    inputIds[3][1] = 2;
    inputIds[3][2] = 3;
    inputIds[3][3] = 4;
    inputIds[3][4] = 5;
    inputIds[3][5] = 8;
    inputIds[3][6] = 9;
    inputIds[3][7] = 10;
    inputIds[3][8] = 11;
    inputIds[3][9] = 12;
    inputIds[3][10] = 13;
    inputIds[3][11] = 14;
    inputIds[3][12] = 15;
    inputIds[3][13] = 16;
    inputIds[3][14] = 17;
    inputIds[3][15] = 18;
    inputIds[3][16] = 19;
    inputIds[3][17] = 20;
    inputIds[3][18] = 21;
    inputIds[3][19] = 22;
    inputIds[3][20] = 23;
    inputIds[3][21] = 24;
    inputIds[3][22] = 25;
    inputIds[3][23] = 27;
    inputIds[3][24] = 28;
    inputIds[3][25] = 29;
    inputIds[3][26] = 30;
    inputIds[3][27] = 31;
    inputIds[3][28] = 32;
    inputIds[3][29] = 33;
    inputIds[3][30] = 34;
    inputIds[3][31] = 35;
    inputIds[3][32] = 36;
    inputIds[3][33] = 37;
    inputIds[4].resize(36);
    inputIds[4][0] = 1;
    inputIds[4][1] = 2;
    inputIds[4][2] = 3;
    inputIds[4][3] = 4;
    inputIds[4][4] = 5;
    inputIds[4][5] = 6;
    inputIds[4][6] = 8;
    inputIds[4][7] = 9;
    inputIds[4][8] = 10;
    inputIds[4][9] = 11;
    inputIds[4][10] = 12;
    inputIds[4][11] = 13;
    inputIds[4][12] = 14;
    inputIds[4][13] = 15;
    inputIds[4][14] = 16;
    inputIds[4][15] = 17;
    inputIds[4][16] = 18;
    inputIds[4][17] = 19;
    inputIds[4][18] = 20;
    inputIds[4][19] = 21;
    inputIds[4][20] = 22;
    inputIds[4][21] = 23;
    inputIds[4][22] = 24;
    inputIds[4][23] = 25;
    inputIds[4][24] = 26;
    inputIds[4][25] = 27;
    inputIds[4][26] = 28;
    inputIds[4][27] = 29;
    inputIds[4][28] = 30;
    inputIds[4][29] = 31;
    inputIds[4][30] = 32;
    inputIds[4][31] = 33;
    inputIds[4][32] = 34;
    inputIds[4][33] = 35;
    inputIds[4][34] = 36;
    inputIds[4][35] = 37;
    inputIds[5].resize(36);
    inputIds[5][0] = 1;
    inputIds[5][1] = 2;
    inputIds[5][2] = 3;
    inputIds[5][3] = 4;
    inputIds[5][4] = 5;
    inputIds[5][5] = 6;
    inputIds[5][6] = 8;
    inputIds[5][7] = 9;
    inputIds[5][8] = 10;
    inputIds[5][9] = 11;
    inputIds[5][10] = 12;
    inputIds[5][11] = 13;
    inputIds[5][12] = 14;
    inputIds[5][13] = 15;
    inputIds[5][14] = 16;
    inputIds[5][15] = 17;
    inputIds[5][16] = 18;
    inputIds[5][17] = 19;
    inputIds[5][18] = 20;
    inputIds[5][19] = 21;
    inputIds[5][20] = 22;
    inputIds[5][21] = 23;
    inputIds[5][22] = 24;
    inputIds[5][23] = 25;
    inputIds[5][24] = 26;
    inputIds[5][25] = 27;
    inputIds[5][26] = 28;
    inputIds[5][27] = 29;
    inputIds[5][28] = 30;
    inputIds[5][29] = 31;
    inputIds[5][30] = 32;
    inputIds[5][31] = 33;
    inputIds[5][32] = 34;
    inputIds[5][33] = 35;
    inputIds[5][34] = 36;
    inputIds[5][35] = 37;
    inputIds[6].resize(36);
    inputIds[6][0] = 1;
    inputIds[6][1] = 2;
    inputIds[6][2] = 3;
    inputIds[6][3] = 4;
    inputIds[6][4] = 5;
    inputIds[6][5] = 6;
    inputIds[6][6] = 7;
    inputIds[6][7] = 8;
    inputIds[6][8] = 9;
    inputIds[6][9] = 10;
    inputIds[6][10] = 11;
    inputIds[6][11] = 12;
    inputIds[6][12] = 13;
    inputIds[6][13] = 14;
    inputIds[6][14] = 15;
    inputIds[6][15] = 16;
    inputIds[6][16] = 17;
    inputIds[6][17] = 18;
    inputIds[6][18] = 19;
    inputIds[6][19] = 20;
    inputIds[6][20] = 21;
    inputIds[6][21] = 22;
    inputIds[6][22] = 23;
    inputIds[6][23] = 24;
    inputIds[6][24] = 25;
    inputIds[6][25] = 27;
    inputIds[6][26] = 28;
    inputIds[6][27] = 29;
    inputIds[6][28] = 30;
    inputIds[6][29] = 31;
    inputIds[6][30] = 32;
    inputIds[6][31] = 33;
    inputIds[6][32] = 34;
    inputIds[6][33] = 35;
    inputIds[6][34] = 36;
    inputIds[6][35] = 37;
    inputIds[7].resize(36);
    inputIds[7][0] = 1;
    inputIds[7][1] = 2;
    inputIds[7][2] = 3;
    inputIds[7][3] = 4;
    inputIds[7][4] = 5;
    inputIds[7][5] = 6;
    inputIds[7][6] = 7;
    inputIds[7][7] = 8;
    inputIds[7][8] = 9;
    inputIds[7][9] = 10;
    inputIds[7][10] = 11;
    inputIds[7][11] = 12;
    inputIds[7][12] = 13;
    inputIds[7][13] = 14;
    inputIds[7][14] = 15;
    inputIds[7][15] = 16;
    inputIds[7][16] = 17;
    inputIds[7][17] = 18;
    inputIds[7][18] = 19;
    inputIds[7][19] = 20;
    inputIds[7][20] = 21;
    inputIds[7][21] = 22;
    inputIds[7][22] = 23;
    inputIds[7][23] = 24;
    inputIds[7][24] = 25;
    inputIds[7][25] = 27;
    inputIds[7][26] = 28;
    inputIds[7][27] = 29;
    inputIds[7][28] = 30;
    inputIds[7][29] = 31;
    inputIds[7][30] = 32;
    inputIds[7][31] = 33;
    inputIds[7][32] = 34;
    inputIds[7][33] = 35;
    inputIds[7][34] = 36;
    inputIds[7][35] = 37;
    inputIds[8].resize(32);
    inputIds[8][0] = 1;
    inputIds[8][1] = 2;
    inputIds[8][2] = 3;
    inputIds[8][3] = 8;
    inputIds[8][4] = 9;
    inputIds[8][5] = 10;
    inputIds[8][6] = 11;
    inputIds[8][7] = 12;
    inputIds[8][8] = 13;
    inputIds[8][9] = 14;
    inputIds[8][10] = 15;
    inputIds[8][11] = 16;
    inputIds[8][12] = 17;
    inputIds[8][13] = 18;
    inputIds[8][14] = 19;
    inputIds[8][15] = 20;
    inputIds[8][16] = 21;
    inputIds[8][17] = 22;
    inputIds[8][18] = 23;
    inputIds[8][19] = 24;
    inputIds[8][20] = 25;
    inputIds[8][21] = 27;
    inputIds[8][22] = 28;
    inputIds[8][23] = 29;
    inputIds[8][24] = 30;
    inputIds[8][25] = 31;
    inputIds[8][26] = 32;
    inputIds[8][27] = 33;
    inputIds[8][28] = 34;
    inputIds[8][29] = 35;
    inputIds[8][30] = 36;
    inputIds[8][31] = 37;
    inputIds[9].resize(34);
    inputIds[9][0] = 1;
    inputIds[9][1] = 2;
    inputIds[9][2] = 3;
    inputIds[9][3] = 4;
    inputIds[9][4] = 5;
    inputIds[9][5] = 8;
    inputIds[9][6] = 9;
    inputIds[9][7] = 10;
    inputIds[9][8] = 11;
    inputIds[9][9] = 12;
    inputIds[9][10] = 13;
    inputIds[9][11] = 14;
    inputIds[9][12] = 15;
    inputIds[9][13] = 16;
    inputIds[9][14] = 17;
    inputIds[9][15] = 18;
    inputIds[9][16] = 19;
    inputIds[9][17] = 20;
    inputIds[9][18] = 21;
    inputIds[9][19] = 22;
    inputIds[9][20] = 23;
    inputIds[9][21] = 24;
    inputIds[9][22] = 25;
    inputIds[9][23] = 27;
    inputIds[9][24] = 28;
    inputIds[9][25] = 29;
    inputIds[9][26] = 30;
    inputIds[9][27] = 31;
    inputIds[9][28] = 32;
    inputIds[9][29] = 33;
    inputIds[9][30] = 34;
    inputIds[9][31] = 35;
    inputIds[9][32] = 36;
    inputIds[9][33] = 37;
    inputIds[10].resize(34);
    inputIds[10][0] = 1;
    inputIds[10][1] = 2;
    inputIds[10][2] = 3;
    inputIds[10][3] = 4;
    inputIds[10][4] = 5;
    inputIds[10][5] = 8;
    inputIds[10][6] = 9;
    inputIds[10][7] = 10;
    inputIds[10][8] = 11;
    inputIds[10][9] = 12;
    inputIds[10][10] = 13;
    inputIds[10][11] = 14;
    inputIds[10][12] = 15;
    inputIds[10][13] = 16;
    inputIds[10][14] = 17;
    inputIds[10][15] = 18;
    inputIds[10][16] = 19;
    inputIds[10][17] = 20;
    inputIds[10][18] = 21;
    inputIds[10][19] = 22;
    inputIds[10][20] = 23;
    inputIds[10][21] = 24;
    inputIds[10][22] = 25;
    inputIds[10][23] = 27;
    inputIds[10][24] = 28;
    inputIds[10][25] = 29;
    inputIds[10][26] = 30;
    inputIds[10][27] = 31;
    inputIds[10][28] = 32;
    inputIds[10][29] = 33;
    inputIds[10][30] = 34;
    inputIds[10][31] = 35;
    inputIds[10][32] = 36;
    inputIds[10][33] = 37;
    inputIds[11].resize(34);
    inputIds[11][0] = 1;
    inputIds[11][1] = 2;
    inputIds[11][2] = 3;
    inputIds[11][3] = 4;
    inputIds[11][4] = 5;
    inputIds[11][5] = 8;
    inputIds[11][6] = 9;
    inputIds[11][7] = 10;
    inputIds[11][8] = 11;
    inputIds[11][9] = 12;
    inputIds[11][10] = 13;
    inputIds[11][11] = 14;
    inputIds[11][12] = 15;
    inputIds[11][13] = 16;
    inputIds[11][14] = 17;
    inputIds[11][15] = 18;
    inputIds[11][16] = 19;
    inputIds[11][17] = 20;
    inputIds[11][18] = 21;
    inputIds[11][19] = 22;
    inputIds[11][20] = 23;
    inputIds[11][21] = 24;
    inputIds[11][22] = 25;
    inputIds[11][23] = 27;
    inputIds[11][24] = 28;
    inputIds[11][25] = 29;
    inputIds[11][26] = 30;
    inputIds[11][27] = 31;
    inputIds[11][28] = 32;
    inputIds[11][29] = 33;
    inputIds[11][30] = 34;
    inputIds[11][31] = 35;
    inputIds[11][32] = 36;
    inputIds[11][33] = 37;
    inputIds[12].resize(34);
    inputIds[12][0] = 1;
    inputIds[12][1] = 2;
    inputIds[12][2] = 3;
    inputIds[12][3] = 4;
    inputIds[12][4] = 5;
    inputIds[12][5] = 8;
    inputIds[12][6] = 9;
    inputIds[12][7] = 10;
    inputIds[12][8] = 11;
    inputIds[12][9] = 12;
    inputIds[12][10] = 13;
    inputIds[12][11] = 14;
    inputIds[12][12] = 15;
    inputIds[12][13] = 16;
    inputIds[12][14] = 17;
    inputIds[12][15] = 18;
    inputIds[12][16] = 19;
    inputIds[12][17] = 20;
    inputIds[12][18] = 21;
    inputIds[12][19] = 22;
    inputIds[12][20] = 23;
    inputIds[12][21] = 24;
    inputIds[12][22] = 25;
    inputIds[12][23] = 27;
    inputIds[12][24] = 28;
    inputIds[12][25] = 29;
    inputIds[12][26] = 30;
    inputIds[12][27] = 31;
    inputIds[12][28] = 32;
    inputIds[12][29] = 33;
    inputIds[12][30] = 34;
    inputIds[12][31] = 35;
    inputIds[12][32] = 36;
    inputIds[12][33] = 37;
    inputIds[13].resize(1);
    inputIds[13][0] = 16;
    inputIds[14].resize(1);
    inputIds[14][0] = 16;
    inputIds[15].resize(1);
    inputIds[15][0] = 18;
    inputIds[16].resize(1);
    inputIds[16][0] = 18;
    inputIds[17].resize(1);
    inputIds[17][0] = 17;
    inputIds[18].resize(1);
    inputIds[18][0] = 17;
    inputIds[19].resize(36);
    inputIds[19][0] = 1;
    inputIds[19][1] = 2;
    inputIds[19][2] = 3;
    inputIds[19][3] = 4;
    inputIds[19][4] = 5;
    inputIds[19][5] = 6;
    inputIds[19][6] = 8;
    inputIds[19][7] = 9;
    inputIds[19][8] = 10;
    inputIds[19][9] = 11;
    inputIds[19][10] = 12;
    inputIds[19][11] = 13;
    inputIds[19][12] = 14;
    inputIds[19][13] = 15;
    inputIds[19][14] = 16;
    inputIds[19][15] = 17;
    inputIds[19][16] = 18;
    inputIds[19][17] = 19;
    inputIds[19][18] = 20;
    inputIds[19][19] = 21;
    inputIds[19][20] = 22;
    inputIds[19][21] = 23;
    inputIds[19][22] = 24;
    inputIds[19][23] = 25;
    inputIds[19][24] = 26;
    inputIds[19][25] = 27;
    inputIds[19][26] = 28;
    inputIds[19][27] = 29;
    inputIds[19][28] = 30;
    inputIds[19][29] = 31;
    inputIds[19][30] = 32;
    inputIds[19][31] = 33;
    inputIds[19][32] = 34;
    inputIds[19][33] = 35;
    inputIds[19][34] = 36;
    inputIds[19][35] = 37;
    inputIds[20].resize(36);
    inputIds[20][0] = 1;
    inputIds[20][1] = 2;
    inputIds[20][2] = 3;
    inputIds[20][3] = 4;
    inputIds[20][4] = 5;
    inputIds[20][5] = 6;
    inputIds[20][6] = 8;
    inputIds[20][7] = 9;
    inputIds[20][8] = 10;
    inputIds[20][9] = 11;
    inputIds[20][10] = 12;
    inputIds[20][11] = 13;
    inputIds[20][12] = 14;
    inputIds[20][13] = 15;
    inputIds[20][14] = 16;
    inputIds[20][15] = 17;
    inputIds[20][16] = 18;
    inputIds[20][17] = 19;
    inputIds[20][18] = 20;
    inputIds[20][19] = 21;
    inputIds[20][20] = 22;
    inputIds[20][21] = 23;
    inputIds[20][22] = 24;
    inputIds[20][23] = 25;
    inputIds[20][24] = 26;
    inputIds[20][25] = 27;
    inputIds[20][26] = 28;
    inputIds[20][27] = 29;
    inputIds[20][28] = 30;
    inputIds[20][29] = 31;
    inputIds[20][30] = 32;
    inputIds[20][31] = 33;
    inputIds[20][32] = 34;
    inputIds[20][33] = 35;
    inputIds[20][34] = 36;
    inputIds[20][35] = 37;
    inputIds[21].resize(32);
    inputIds[21][0] = 1;
    inputIds[21][1] = 2;
    inputIds[21][2] = 3;
    inputIds[21][3] = 8;
    inputIds[21][4] = 9;
    inputIds[21][5] = 10;
    inputIds[21][6] = 11;
    inputIds[21][7] = 12;
    inputIds[21][8] = 13;
    inputIds[21][9] = 14;
    inputIds[21][10] = 15;
    inputIds[21][11] = 16;
    inputIds[21][12] = 17;
    inputIds[21][13] = 18;
    inputIds[21][14] = 19;
    inputIds[21][15] = 20;
    inputIds[21][16] = 21;
    inputIds[21][17] = 22;
    inputIds[21][18] = 23;
    inputIds[21][19] = 24;
    inputIds[21][20] = 25;
    inputIds[21][21] = 27;
    inputIds[21][22] = 28;
    inputIds[21][23] = 29;
    inputIds[21][24] = 30;
    inputIds[21][25] = 31;
    inputIds[21][26] = 32;
    inputIds[21][27] = 33;
    inputIds[21][28] = 34;
    inputIds[21][29] = 35;
    inputIds[21][30] = 36;
    inputIds[21][31] = 37;
    inputIds[22].resize(12);
    inputIds[22][0] = 1;
    inputIds[22][1] = 13;
    inputIds[22][2] = 14;
    inputIds[22][3] = 15;
    inputIds[22][4] = 16;
    inputIds[22][5] = 17;
    inputIds[22][6] = 18;
    inputIds[22][7] = 27;
    inputIds[22][8] = 28;
    inputIds[22][9] = 29;
    inputIds[22][10] = 30;
    inputIds[22][11] = 31;
    inputIds[23].resize(11);
    inputIds[23][0] = 13;
    inputIds[23][1] = 14;
    inputIds[23][2] = 15;
    inputIds[23][3] = 16;
    inputIds[23][4] = 17;
    inputIds[23][5] = 18;
    inputIds[23][6] = 33;
    inputIds[23][7] = 34;
    inputIds[23][8] = 35;
    inputIds[23][9] = 36;
    inputIds[23][10] = 37;
    inputIds[24].resize(13);
    inputIds[24][0] = 1;
    inputIds[24][1] = 13;
    inputIds[24][2] = 14;
    inputIds[24][3] = 15;
    inputIds[24][4] = 16;
    inputIds[24][5] = 17;
    inputIds[24][6] = 18;
    inputIds[24][7] = 25;
    inputIds[24][8] = 27;
    inputIds[24][9] = 28;
    inputIds[24][10] = 29;
    inputIds[24][11] = 30;
    inputIds[24][12] = 31;
    inputIds[25].resize(13);
    inputIds[25][0] = 13;
    inputIds[25][1] = 14;
    inputIds[25][2] = 15;
    inputIds[25][3] = 16;
    inputIds[25][4] = 17;
    inputIds[25][5] = 18;
    inputIds[25][6] = 25;
    inputIds[25][7] = 32;
    inputIds[25][8] = 33;
    inputIds[25][9] = 34;
    inputIds[25][10] = 35;
    inputIds[25][11] = 36;
    inputIds[25][12] = 37;
}

/*Constructeur*/
Stereo3DSR1::Stereo3DSR1() {

}

/*Destructeur*/
Stereo3DSR1::~Stereo3DSR1() {

}

MStatus Stereo3DSR1::compute(const MPlug& plug, MDataBlock& data) {
    unsigned int i_output;

    /*Retrouve l'id de l'output*/
    for (i_output = 0; i_output < ::inputIds.size(); i_output++) {
        if (output[i_output] == plug)
            break;
    }

    //Si output pas trouve
    if (i_output == ::inputIds.size()) return MS::kUnknownParameter;

    /*Contiendra les inFloat*/
    std::vector<float> inputFloat;
    inputFloat.resize(NUMBER_OF_INPUT);

    //recupere les float des entrees
    for (unsigned int i_input = 0; i_input < ::inputIds[i_output].size(); i_input++) {
        unsigned int input_id = ::inputIds[i_output][i_input] - 1;
        inputFloat[input_id] = data.inputValue(input[input_id]).asFloat();
    }

    i_output++;

    data.outputValue(plug).setFloat(getOutput(i_output, inputFloat));
    data.setClean(plug);

    return MS::kSuccess;
}

void* Stereo3DSR1::creator() {
    return new Stereo3DSR1();
}

MStatus Stereo3DSR1::initialize() {
    MStatus stat;

    /*Create the inputs*/
    MFnNumericAttribute *nAttr;
    for (unsigned int i = 0; i < NUMBER_OF_INPUT; i++) {
        nAttr = new MFnNumericAttribute();

        input[i] = nAttr->create(wxString::Format(L"input%d", i + 1).wc_str(), wxString::Format(L"in%d", i + 1).wc_str(), MFnNumericData::kFloat, 0.0);

        nAttr->setStorable(true);
        //nAttr->setHidden(true);
        nAttr->setKeyable(false);

        stat = addAttribute(input[i]);
        if (!stat) {
            stat.perror("addAttribute");
            return stat;
        }
    }

    /*Browse output list*/
    for (unsigned int i = 0; i < ::inputIds.size(); i++) {
        nAttr = new MFnNumericAttribute();

        output[i] = nAttr->create(wxString::Format(L"output%d", i + 1).wc_str(), wxString::Format(L"out%d", i + 1).wc_str(), MFnNumericData::kFloat, 0.0);

        // Attribute is read-only because it is an output attribute
        nAttr->setWritable(false);
        // Attribute will not be written to files when this type of node is stored
        //nAttr->setStorable(false);

        stat = addAttribute(output[i]);
        if (!stat) {
            stat.perror("addAttribute");
            return stat;
        }

        /*Browse input list connected to this output*/
        for (unsigned int j = 0; j < ::inputIds[i].size(); j++) {
            /*Connects the input and the output*/
            stat = attributeAffects(input[CONV_INPUT_ID(::inputIds[i][j])], output[i]);
            if (!stat) {
                stat.perror("attributeAffects");
                return stat;
            }
        }
    }

    return MS::kSuccess;

}

