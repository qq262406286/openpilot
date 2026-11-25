#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5698892601775144333) {
   out_5698892601775144333[0] = delta_x[0] + nom_x[0];
   out_5698892601775144333[1] = delta_x[1] + nom_x[1];
   out_5698892601775144333[2] = delta_x[2] + nom_x[2];
   out_5698892601775144333[3] = delta_x[3] + nom_x[3];
   out_5698892601775144333[4] = delta_x[4] + nom_x[4];
   out_5698892601775144333[5] = delta_x[5] + nom_x[5];
   out_5698892601775144333[6] = delta_x[6] + nom_x[6];
   out_5698892601775144333[7] = delta_x[7] + nom_x[7];
   out_5698892601775144333[8] = delta_x[8] + nom_x[8];
   out_5698892601775144333[9] = delta_x[9] + nom_x[9];
   out_5698892601775144333[10] = delta_x[10] + nom_x[10];
   out_5698892601775144333[11] = delta_x[11] + nom_x[11];
   out_5698892601775144333[12] = delta_x[12] + nom_x[12];
   out_5698892601775144333[13] = delta_x[13] + nom_x[13];
   out_5698892601775144333[14] = delta_x[14] + nom_x[14];
   out_5698892601775144333[15] = delta_x[15] + nom_x[15];
   out_5698892601775144333[16] = delta_x[16] + nom_x[16];
   out_5698892601775144333[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2433924394267411465) {
   out_2433924394267411465[0] = -nom_x[0] + true_x[0];
   out_2433924394267411465[1] = -nom_x[1] + true_x[1];
   out_2433924394267411465[2] = -nom_x[2] + true_x[2];
   out_2433924394267411465[3] = -nom_x[3] + true_x[3];
   out_2433924394267411465[4] = -nom_x[4] + true_x[4];
   out_2433924394267411465[5] = -nom_x[5] + true_x[5];
   out_2433924394267411465[6] = -nom_x[6] + true_x[6];
   out_2433924394267411465[7] = -nom_x[7] + true_x[7];
   out_2433924394267411465[8] = -nom_x[8] + true_x[8];
   out_2433924394267411465[9] = -nom_x[9] + true_x[9];
   out_2433924394267411465[10] = -nom_x[10] + true_x[10];
   out_2433924394267411465[11] = -nom_x[11] + true_x[11];
   out_2433924394267411465[12] = -nom_x[12] + true_x[12];
   out_2433924394267411465[13] = -nom_x[13] + true_x[13];
   out_2433924394267411465[14] = -nom_x[14] + true_x[14];
   out_2433924394267411465[15] = -nom_x[15] + true_x[15];
   out_2433924394267411465[16] = -nom_x[16] + true_x[16];
   out_2433924394267411465[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4061090763562943725) {
   out_4061090763562943725[0] = 1.0;
   out_4061090763562943725[1] = 0.0;
   out_4061090763562943725[2] = 0.0;
   out_4061090763562943725[3] = 0.0;
   out_4061090763562943725[4] = 0.0;
   out_4061090763562943725[5] = 0.0;
   out_4061090763562943725[6] = 0.0;
   out_4061090763562943725[7] = 0.0;
   out_4061090763562943725[8] = 0.0;
   out_4061090763562943725[9] = 0.0;
   out_4061090763562943725[10] = 0.0;
   out_4061090763562943725[11] = 0.0;
   out_4061090763562943725[12] = 0.0;
   out_4061090763562943725[13] = 0.0;
   out_4061090763562943725[14] = 0.0;
   out_4061090763562943725[15] = 0.0;
   out_4061090763562943725[16] = 0.0;
   out_4061090763562943725[17] = 0.0;
   out_4061090763562943725[18] = 0.0;
   out_4061090763562943725[19] = 1.0;
   out_4061090763562943725[20] = 0.0;
   out_4061090763562943725[21] = 0.0;
   out_4061090763562943725[22] = 0.0;
   out_4061090763562943725[23] = 0.0;
   out_4061090763562943725[24] = 0.0;
   out_4061090763562943725[25] = 0.0;
   out_4061090763562943725[26] = 0.0;
   out_4061090763562943725[27] = 0.0;
   out_4061090763562943725[28] = 0.0;
   out_4061090763562943725[29] = 0.0;
   out_4061090763562943725[30] = 0.0;
   out_4061090763562943725[31] = 0.0;
   out_4061090763562943725[32] = 0.0;
   out_4061090763562943725[33] = 0.0;
   out_4061090763562943725[34] = 0.0;
   out_4061090763562943725[35] = 0.0;
   out_4061090763562943725[36] = 0.0;
   out_4061090763562943725[37] = 0.0;
   out_4061090763562943725[38] = 1.0;
   out_4061090763562943725[39] = 0.0;
   out_4061090763562943725[40] = 0.0;
   out_4061090763562943725[41] = 0.0;
   out_4061090763562943725[42] = 0.0;
   out_4061090763562943725[43] = 0.0;
   out_4061090763562943725[44] = 0.0;
   out_4061090763562943725[45] = 0.0;
   out_4061090763562943725[46] = 0.0;
   out_4061090763562943725[47] = 0.0;
   out_4061090763562943725[48] = 0.0;
   out_4061090763562943725[49] = 0.0;
   out_4061090763562943725[50] = 0.0;
   out_4061090763562943725[51] = 0.0;
   out_4061090763562943725[52] = 0.0;
   out_4061090763562943725[53] = 0.0;
   out_4061090763562943725[54] = 0.0;
   out_4061090763562943725[55] = 0.0;
   out_4061090763562943725[56] = 0.0;
   out_4061090763562943725[57] = 1.0;
   out_4061090763562943725[58] = 0.0;
   out_4061090763562943725[59] = 0.0;
   out_4061090763562943725[60] = 0.0;
   out_4061090763562943725[61] = 0.0;
   out_4061090763562943725[62] = 0.0;
   out_4061090763562943725[63] = 0.0;
   out_4061090763562943725[64] = 0.0;
   out_4061090763562943725[65] = 0.0;
   out_4061090763562943725[66] = 0.0;
   out_4061090763562943725[67] = 0.0;
   out_4061090763562943725[68] = 0.0;
   out_4061090763562943725[69] = 0.0;
   out_4061090763562943725[70] = 0.0;
   out_4061090763562943725[71] = 0.0;
   out_4061090763562943725[72] = 0.0;
   out_4061090763562943725[73] = 0.0;
   out_4061090763562943725[74] = 0.0;
   out_4061090763562943725[75] = 0.0;
   out_4061090763562943725[76] = 1.0;
   out_4061090763562943725[77] = 0.0;
   out_4061090763562943725[78] = 0.0;
   out_4061090763562943725[79] = 0.0;
   out_4061090763562943725[80] = 0.0;
   out_4061090763562943725[81] = 0.0;
   out_4061090763562943725[82] = 0.0;
   out_4061090763562943725[83] = 0.0;
   out_4061090763562943725[84] = 0.0;
   out_4061090763562943725[85] = 0.0;
   out_4061090763562943725[86] = 0.0;
   out_4061090763562943725[87] = 0.0;
   out_4061090763562943725[88] = 0.0;
   out_4061090763562943725[89] = 0.0;
   out_4061090763562943725[90] = 0.0;
   out_4061090763562943725[91] = 0.0;
   out_4061090763562943725[92] = 0.0;
   out_4061090763562943725[93] = 0.0;
   out_4061090763562943725[94] = 0.0;
   out_4061090763562943725[95] = 1.0;
   out_4061090763562943725[96] = 0.0;
   out_4061090763562943725[97] = 0.0;
   out_4061090763562943725[98] = 0.0;
   out_4061090763562943725[99] = 0.0;
   out_4061090763562943725[100] = 0.0;
   out_4061090763562943725[101] = 0.0;
   out_4061090763562943725[102] = 0.0;
   out_4061090763562943725[103] = 0.0;
   out_4061090763562943725[104] = 0.0;
   out_4061090763562943725[105] = 0.0;
   out_4061090763562943725[106] = 0.0;
   out_4061090763562943725[107] = 0.0;
   out_4061090763562943725[108] = 0.0;
   out_4061090763562943725[109] = 0.0;
   out_4061090763562943725[110] = 0.0;
   out_4061090763562943725[111] = 0.0;
   out_4061090763562943725[112] = 0.0;
   out_4061090763562943725[113] = 0.0;
   out_4061090763562943725[114] = 1.0;
   out_4061090763562943725[115] = 0.0;
   out_4061090763562943725[116] = 0.0;
   out_4061090763562943725[117] = 0.0;
   out_4061090763562943725[118] = 0.0;
   out_4061090763562943725[119] = 0.0;
   out_4061090763562943725[120] = 0.0;
   out_4061090763562943725[121] = 0.0;
   out_4061090763562943725[122] = 0.0;
   out_4061090763562943725[123] = 0.0;
   out_4061090763562943725[124] = 0.0;
   out_4061090763562943725[125] = 0.0;
   out_4061090763562943725[126] = 0.0;
   out_4061090763562943725[127] = 0.0;
   out_4061090763562943725[128] = 0.0;
   out_4061090763562943725[129] = 0.0;
   out_4061090763562943725[130] = 0.0;
   out_4061090763562943725[131] = 0.0;
   out_4061090763562943725[132] = 0.0;
   out_4061090763562943725[133] = 1.0;
   out_4061090763562943725[134] = 0.0;
   out_4061090763562943725[135] = 0.0;
   out_4061090763562943725[136] = 0.0;
   out_4061090763562943725[137] = 0.0;
   out_4061090763562943725[138] = 0.0;
   out_4061090763562943725[139] = 0.0;
   out_4061090763562943725[140] = 0.0;
   out_4061090763562943725[141] = 0.0;
   out_4061090763562943725[142] = 0.0;
   out_4061090763562943725[143] = 0.0;
   out_4061090763562943725[144] = 0.0;
   out_4061090763562943725[145] = 0.0;
   out_4061090763562943725[146] = 0.0;
   out_4061090763562943725[147] = 0.0;
   out_4061090763562943725[148] = 0.0;
   out_4061090763562943725[149] = 0.0;
   out_4061090763562943725[150] = 0.0;
   out_4061090763562943725[151] = 0.0;
   out_4061090763562943725[152] = 1.0;
   out_4061090763562943725[153] = 0.0;
   out_4061090763562943725[154] = 0.0;
   out_4061090763562943725[155] = 0.0;
   out_4061090763562943725[156] = 0.0;
   out_4061090763562943725[157] = 0.0;
   out_4061090763562943725[158] = 0.0;
   out_4061090763562943725[159] = 0.0;
   out_4061090763562943725[160] = 0.0;
   out_4061090763562943725[161] = 0.0;
   out_4061090763562943725[162] = 0.0;
   out_4061090763562943725[163] = 0.0;
   out_4061090763562943725[164] = 0.0;
   out_4061090763562943725[165] = 0.0;
   out_4061090763562943725[166] = 0.0;
   out_4061090763562943725[167] = 0.0;
   out_4061090763562943725[168] = 0.0;
   out_4061090763562943725[169] = 0.0;
   out_4061090763562943725[170] = 0.0;
   out_4061090763562943725[171] = 1.0;
   out_4061090763562943725[172] = 0.0;
   out_4061090763562943725[173] = 0.0;
   out_4061090763562943725[174] = 0.0;
   out_4061090763562943725[175] = 0.0;
   out_4061090763562943725[176] = 0.0;
   out_4061090763562943725[177] = 0.0;
   out_4061090763562943725[178] = 0.0;
   out_4061090763562943725[179] = 0.0;
   out_4061090763562943725[180] = 0.0;
   out_4061090763562943725[181] = 0.0;
   out_4061090763562943725[182] = 0.0;
   out_4061090763562943725[183] = 0.0;
   out_4061090763562943725[184] = 0.0;
   out_4061090763562943725[185] = 0.0;
   out_4061090763562943725[186] = 0.0;
   out_4061090763562943725[187] = 0.0;
   out_4061090763562943725[188] = 0.0;
   out_4061090763562943725[189] = 0.0;
   out_4061090763562943725[190] = 1.0;
   out_4061090763562943725[191] = 0.0;
   out_4061090763562943725[192] = 0.0;
   out_4061090763562943725[193] = 0.0;
   out_4061090763562943725[194] = 0.0;
   out_4061090763562943725[195] = 0.0;
   out_4061090763562943725[196] = 0.0;
   out_4061090763562943725[197] = 0.0;
   out_4061090763562943725[198] = 0.0;
   out_4061090763562943725[199] = 0.0;
   out_4061090763562943725[200] = 0.0;
   out_4061090763562943725[201] = 0.0;
   out_4061090763562943725[202] = 0.0;
   out_4061090763562943725[203] = 0.0;
   out_4061090763562943725[204] = 0.0;
   out_4061090763562943725[205] = 0.0;
   out_4061090763562943725[206] = 0.0;
   out_4061090763562943725[207] = 0.0;
   out_4061090763562943725[208] = 0.0;
   out_4061090763562943725[209] = 1.0;
   out_4061090763562943725[210] = 0.0;
   out_4061090763562943725[211] = 0.0;
   out_4061090763562943725[212] = 0.0;
   out_4061090763562943725[213] = 0.0;
   out_4061090763562943725[214] = 0.0;
   out_4061090763562943725[215] = 0.0;
   out_4061090763562943725[216] = 0.0;
   out_4061090763562943725[217] = 0.0;
   out_4061090763562943725[218] = 0.0;
   out_4061090763562943725[219] = 0.0;
   out_4061090763562943725[220] = 0.0;
   out_4061090763562943725[221] = 0.0;
   out_4061090763562943725[222] = 0.0;
   out_4061090763562943725[223] = 0.0;
   out_4061090763562943725[224] = 0.0;
   out_4061090763562943725[225] = 0.0;
   out_4061090763562943725[226] = 0.0;
   out_4061090763562943725[227] = 0.0;
   out_4061090763562943725[228] = 1.0;
   out_4061090763562943725[229] = 0.0;
   out_4061090763562943725[230] = 0.0;
   out_4061090763562943725[231] = 0.0;
   out_4061090763562943725[232] = 0.0;
   out_4061090763562943725[233] = 0.0;
   out_4061090763562943725[234] = 0.0;
   out_4061090763562943725[235] = 0.0;
   out_4061090763562943725[236] = 0.0;
   out_4061090763562943725[237] = 0.0;
   out_4061090763562943725[238] = 0.0;
   out_4061090763562943725[239] = 0.0;
   out_4061090763562943725[240] = 0.0;
   out_4061090763562943725[241] = 0.0;
   out_4061090763562943725[242] = 0.0;
   out_4061090763562943725[243] = 0.0;
   out_4061090763562943725[244] = 0.0;
   out_4061090763562943725[245] = 0.0;
   out_4061090763562943725[246] = 0.0;
   out_4061090763562943725[247] = 1.0;
   out_4061090763562943725[248] = 0.0;
   out_4061090763562943725[249] = 0.0;
   out_4061090763562943725[250] = 0.0;
   out_4061090763562943725[251] = 0.0;
   out_4061090763562943725[252] = 0.0;
   out_4061090763562943725[253] = 0.0;
   out_4061090763562943725[254] = 0.0;
   out_4061090763562943725[255] = 0.0;
   out_4061090763562943725[256] = 0.0;
   out_4061090763562943725[257] = 0.0;
   out_4061090763562943725[258] = 0.0;
   out_4061090763562943725[259] = 0.0;
   out_4061090763562943725[260] = 0.0;
   out_4061090763562943725[261] = 0.0;
   out_4061090763562943725[262] = 0.0;
   out_4061090763562943725[263] = 0.0;
   out_4061090763562943725[264] = 0.0;
   out_4061090763562943725[265] = 0.0;
   out_4061090763562943725[266] = 1.0;
   out_4061090763562943725[267] = 0.0;
   out_4061090763562943725[268] = 0.0;
   out_4061090763562943725[269] = 0.0;
   out_4061090763562943725[270] = 0.0;
   out_4061090763562943725[271] = 0.0;
   out_4061090763562943725[272] = 0.0;
   out_4061090763562943725[273] = 0.0;
   out_4061090763562943725[274] = 0.0;
   out_4061090763562943725[275] = 0.0;
   out_4061090763562943725[276] = 0.0;
   out_4061090763562943725[277] = 0.0;
   out_4061090763562943725[278] = 0.0;
   out_4061090763562943725[279] = 0.0;
   out_4061090763562943725[280] = 0.0;
   out_4061090763562943725[281] = 0.0;
   out_4061090763562943725[282] = 0.0;
   out_4061090763562943725[283] = 0.0;
   out_4061090763562943725[284] = 0.0;
   out_4061090763562943725[285] = 1.0;
   out_4061090763562943725[286] = 0.0;
   out_4061090763562943725[287] = 0.0;
   out_4061090763562943725[288] = 0.0;
   out_4061090763562943725[289] = 0.0;
   out_4061090763562943725[290] = 0.0;
   out_4061090763562943725[291] = 0.0;
   out_4061090763562943725[292] = 0.0;
   out_4061090763562943725[293] = 0.0;
   out_4061090763562943725[294] = 0.0;
   out_4061090763562943725[295] = 0.0;
   out_4061090763562943725[296] = 0.0;
   out_4061090763562943725[297] = 0.0;
   out_4061090763562943725[298] = 0.0;
   out_4061090763562943725[299] = 0.0;
   out_4061090763562943725[300] = 0.0;
   out_4061090763562943725[301] = 0.0;
   out_4061090763562943725[302] = 0.0;
   out_4061090763562943725[303] = 0.0;
   out_4061090763562943725[304] = 1.0;
   out_4061090763562943725[305] = 0.0;
   out_4061090763562943725[306] = 0.0;
   out_4061090763562943725[307] = 0.0;
   out_4061090763562943725[308] = 0.0;
   out_4061090763562943725[309] = 0.0;
   out_4061090763562943725[310] = 0.0;
   out_4061090763562943725[311] = 0.0;
   out_4061090763562943725[312] = 0.0;
   out_4061090763562943725[313] = 0.0;
   out_4061090763562943725[314] = 0.0;
   out_4061090763562943725[315] = 0.0;
   out_4061090763562943725[316] = 0.0;
   out_4061090763562943725[317] = 0.0;
   out_4061090763562943725[318] = 0.0;
   out_4061090763562943725[319] = 0.0;
   out_4061090763562943725[320] = 0.0;
   out_4061090763562943725[321] = 0.0;
   out_4061090763562943725[322] = 0.0;
   out_4061090763562943725[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7838812159663297288) {
   out_7838812159663297288[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7838812159663297288[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7838812159663297288[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7838812159663297288[3] = dt*state[12] + state[3];
   out_7838812159663297288[4] = dt*state[13] + state[4];
   out_7838812159663297288[5] = dt*state[14] + state[5];
   out_7838812159663297288[6] = state[6];
   out_7838812159663297288[7] = state[7];
   out_7838812159663297288[8] = state[8];
   out_7838812159663297288[9] = state[9];
   out_7838812159663297288[10] = state[10];
   out_7838812159663297288[11] = state[11];
   out_7838812159663297288[12] = state[12];
   out_7838812159663297288[13] = state[13];
   out_7838812159663297288[14] = state[14];
   out_7838812159663297288[15] = state[15];
   out_7838812159663297288[16] = state[16];
   out_7838812159663297288[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4501814603304434307) {
   out_4501814603304434307[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4501814603304434307[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4501814603304434307[2] = 0;
   out_4501814603304434307[3] = 0;
   out_4501814603304434307[4] = 0;
   out_4501814603304434307[5] = 0;
   out_4501814603304434307[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4501814603304434307[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4501814603304434307[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4501814603304434307[9] = 0;
   out_4501814603304434307[10] = 0;
   out_4501814603304434307[11] = 0;
   out_4501814603304434307[12] = 0;
   out_4501814603304434307[13] = 0;
   out_4501814603304434307[14] = 0;
   out_4501814603304434307[15] = 0;
   out_4501814603304434307[16] = 0;
   out_4501814603304434307[17] = 0;
   out_4501814603304434307[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4501814603304434307[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4501814603304434307[20] = 0;
   out_4501814603304434307[21] = 0;
   out_4501814603304434307[22] = 0;
   out_4501814603304434307[23] = 0;
   out_4501814603304434307[24] = 0;
   out_4501814603304434307[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4501814603304434307[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4501814603304434307[27] = 0;
   out_4501814603304434307[28] = 0;
   out_4501814603304434307[29] = 0;
   out_4501814603304434307[30] = 0;
   out_4501814603304434307[31] = 0;
   out_4501814603304434307[32] = 0;
   out_4501814603304434307[33] = 0;
   out_4501814603304434307[34] = 0;
   out_4501814603304434307[35] = 0;
   out_4501814603304434307[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4501814603304434307[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4501814603304434307[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4501814603304434307[39] = 0;
   out_4501814603304434307[40] = 0;
   out_4501814603304434307[41] = 0;
   out_4501814603304434307[42] = 0;
   out_4501814603304434307[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4501814603304434307[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4501814603304434307[45] = 0;
   out_4501814603304434307[46] = 0;
   out_4501814603304434307[47] = 0;
   out_4501814603304434307[48] = 0;
   out_4501814603304434307[49] = 0;
   out_4501814603304434307[50] = 0;
   out_4501814603304434307[51] = 0;
   out_4501814603304434307[52] = 0;
   out_4501814603304434307[53] = 0;
   out_4501814603304434307[54] = 0;
   out_4501814603304434307[55] = 0;
   out_4501814603304434307[56] = 0;
   out_4501814603304434307[57] = 1;
   out_4501814603304434307[58] = 0;
   out_4501814603304434307[59] = 0;
   out_4501814603304434307[60] = 0;
   out_4501814603304434307[61] = 0;
   out_4501814603304434307[62] = 0;
   out_4501814603304434307[63] = 0;
   out_4501814603304434307[64] = 0;
   out_4501814603304434307[65] = 0;
   out_4501814603304434307[66] = dt;
   out_4501814603304434307[67] = 0;
   out_4501814603304434307[68] = 0;
   out_4501814603304434307[69] = 0;
   out_4501814603304434307[70] = 0;
   out_4501814603304434307[71] = 0;
   out_4501814603304434307[72] = 0;
   out_4501814603304434307[73] = 0;
   out_4501814603304434307[74] = 0;
   out_4501814603304434307[75] = 0;
   out_4501814603304434307[76] = 1;
   out_4501814603304434307[77] = 0;
   out_4501814603304434307[78] = 0;
   out_4501814603304434307[79] = 0;
   out_4501814603304434307[80] = 0;
   out_4501814603304434307[81] = 0;
   out_4501814603304434307[82] = 0;
   out_4501814603304434307[83] = 0;
   out_4501814603304434307[84] = 0;
   out_4501814603304434307[85] = dt;
   out_4501814603304434307[86] = 0;
   out_4501814603304434307[87] = 0;
   out_4501814603304434307[88] = 0;
   out_4501814603304434307[89] = 0;
   out_4501814603304434307[90] = 0;
   out_4501814603304434307[91] = 0;
   out_4501814603304434307[92] = 0;
   out_4501814603304434307[93] = 0;
   out_4501814603304434307[94] = 0;
   out_4501814603304434307[95] = 1;
   out_4501814603304434307[96] = 0;
   out_4501814603304434307[97] = 0;
   out_4501814603304434307[98] = 0;
   out_4501814603304434307[99] = 0;
   out_4501814603304434307[100] = 0;
   out_4501814603304434307[101] = 0;
   out_4501814603304434307[102] = 0;
   out_4501814603304434307[103] = 0;
   out_4501814603304434307[104] = dt;
   out_4501814603304434307[105] = 0;
   out_4501814603304434307[106] = 0;
   out_4501814603304434307[107] = 0;
   out_4501814603304434307[108] = 0;
   out_4501814603304434307[109] = 0;
   out_4501814603304434307[110] = 0;
   out_4501814603304434307[111] = 0;
   out_4501814603304434307[112] = 0;
   out_4501814603304434307[113] = 0;
   out_4501814603304434307[114] = 1;
   out_4501814603304434307[115] = 0;
   out_4501814603304434307[116] = 0;
   out_4501814603304434307[117] = 0;
   out_4501814603304434307[118] = 0;
   out_4501814603304434307[119] = 0;
   out_4501814603304434307[120] = 0;
   out_4501814603304434307[121] = 0;
   out_4501814603304434307[122] = 0;
   out_4501814603304434307[123] = 0;
   out_4501814603304434307[124] = 0;
   out_4501814603304434307[125] = 0;
   out_4501814603304434307[126] = 0;
   out_4501814603304434307[127] = 0;
   out_4501814603304434307[128] = 0;
   out_4501814603304434307[129] = 0;
   out_4501814603304434307[130] = 0;
   out_4501814603304434307[131] = 0;
   out_4501814603304434307[132] = 0;
   out_4501814603304434307[133] = 1;
   out_4501814603304434307[134] = 0;
   out_4501814603304434307[135] = 0;
   out_4501814603304434307[136] = 0;
   out_4501814603304434307[137] = 0;
   out_4501814603304434307[138] = 0;
   out_4501814603304434307[139] = 0;
   out_4501814603304434307[140] = 0;
   out_4501814603304434307[141] = 0;
   out_4501814603304434307[142] = 0;
   out_4501814603304434307[143] = 0;
   out_4501814603304434307[144] = 0;
   out_4501814603304434307[145] = 0;
   out_4501814603304434307[146] = 0;
   out_4501814603304434307[147] = 0;
   out_4501814603304434307[148] = 0;
   out_4501814603304434307[149] = 0;
   out_4501814603304434307[150] = 0;
   out_4501814603304434307[151] = 0;
   out_4501814603304434307[152] = 1;
   out_4501814603304434307[153] = 0;
   out_4501814603304434307[154] = 0;
   out_4501814603304434307[155] = 0;
   out_4501814603304434307[156] = 0;
   out_4501814603304434307[157] = 0;
   out_4501814603304434307[158] = 0;
   out_4501814603304434307[159] = 0;
   out_4501814603304434307[160] = 0;
   out_4501814603304434307[161] = 0;
   out_4501814603304434307[162] = 0;
   out_4501814603304434307[163] = 0;
   out_4501814603304434307[164] = 0;
   out_4501814603304434307[165] = 0;
   out_4501814603304434307[166] = 0;
   out_4501814603304434307[167] = 0;
   out_4501814603304434307[168] = 0;
   out_4501814603304434307[169] = 0;
   out_4501814603304434307[170] = 0;
   out_4501814603304434307[171] = 1;
   out_4501814603304434307[172] = 0;
   out_4501814603304434307[173] = 0;
   out_4501814603304434307[174] = 0;
   out_4501814603304434307[175] = 0;
   out_4501814603304434307[176] = 0;
   out_4501814603304434307[177] = 0;
   out_4501814603304434307[178] = 0;
   out_4501814603304434307[179] = 0;
   out_4501814603304434307[180] = 0;
   out_4501814603304434307[181] = 0;
   out_4501814603304434307[182] = 0;
   out_4501814603304434307[183] = 0;
   out_4501814603304434307[184] = 0;
   out_4501814603304434307[185] = 0;
   out_4501814603304434307[186] = 0;
   out_4501814603304434307[187] = 0;
   out_4501814603304434307[188] = 0;
   out_4501814603304434307[189] = 0;
   out_4501814603304434307[190] = 1;
   out_4501814603304434307[191] = 0;
   out_4501814603304434307[192] = 0;
   out_4501814603304434307[193] = 0;
   out_4501814603304434307[194] = 0;
   out_4501814603304434307[195] = 0;
   out_4501814603304434307[196] = 0;
   out_4501814603304434307[197] = 0;
   out_4501814603304434307[198] = 0;
   out_4501814603304434307[199] = 0;
   out_4501814603304434307[200] = 0;
   out_4501814603304434307[201] = 0;
   out_4501814603304434307[202] = 0;
   out_4501814603304434307[203] = 0;
   out_4501814603304434307[204] = 0;
   out_4501814603304434307[205] = 0;
   out_4501814603304434307[206] = 0;
   out_4501814603304434307[207] = 0;
   out_4501814603304434307[208] = 0;
   out_4501814603304434307[209] = 1;
   out_4501814603304434307[210] = 0;
   out_4501814603304434307[211] = 0;
   out_4501814603304434307[212] = 0;
   out_4501814603304434307[213] = 0;
   out_4501814603304434307[214] = 0;
   out_4501814603304434307[215] = 0;
   out_4501814603304434307[216] = 0;
   out_4501814603304434307[217] = 0;
   out_4501814603304434307[218] = 0;
   out_4501814603304434307[219] = 0;
   out_4501814603304434307[220] = 0;
   out_4501814603304434307[221] = 0;
   out_4501814603304434307[222] = 0;
   out_4501814603304434307[223] = 0;
   out_4501814603304434307[224] = 0;
   out_4501814603304434307[225] = 0;
   out_4501814603304434307[226] = 0;
   out_4501814603304434307[227] = 0;
   out_4501814603304434307[228] = 1;
   out_4501814603304434307[229] = 0;
   out_4501814603304434307[230] = 0;
   out_4501814603304434307[231] = 0;
   out_4501814603304434307[232] = 0;
   out_4501814603304434307[233] = 0;
   out_4501814603304434307[234] = 0;
   out_4501814603304434307[235] = 0;
   out_4501814603304434307[236] = 0;
   out_4501814603304434307[237] = 0;
   out_4501814603304434307[238] = 0;
   out_4501814603304434307[239] = 0;
   out_4501814603304434307[240] = 0;
   out_4501814603304434307[241] = 0;
   out_4501814603304434307[242] = 0;
   out_4501814603304434307[243] = 0;
   out_4501814603304434307[244] = 0;
   out_4501814603304434307[245] = 0;
   out_4501814603304434307[246] = 0;
   out_4501814603304434307[247] = 1;
   out_4501814603304434307[248] = 0;
   out_4501814603304434307[249] = 0;
   out_4501814603304434307[250] = 0;
   out_4501814603304434307[251] = 0;
   out_4501814603304434307[252] = 0;
   out_4501814603304434307[253] = 0;
   out_4501814603304434307[254] = 0;
   out_4501814603304434307[255] = 0;
   out_4501814603304434307[256] = 0;
   out_4501814603304434307[257] = 0;
   out_4501814603304434307[258] = 0;
   out_4501814603304434307[259] = 0;
   out_4501814603304434307[260] = 0;
   out_4501814603304434307[261] = 0;
   out_4501814603304434307[262] = 0;
   out_4501814603304434307[263] = 0;
   out_4501814603304434307[264] = 0;
   out_4501814603304434307[265] = 0;
   out_4501814603304434307[266] = 1;
   out_4501814603304434307[267] = 0;
   out_4501814603304434307[268] = 0;
   out_4501814603304434307[269] = 0;
   out_4501814603304434307[270] = 0;
   out_4501814603304434307[271] = 0;
   out_4501814603304434307[272] = 0;
   out_4501814603304434307[273] = 0;
   out_4501814603304434307[274] = 0;
   out_4501814603304434307[275] = 0;
   out_4501814603304434307[276] = 0;
   out_4501814603304434307[277] = 0;
   out_4501814603304434307[278] = 0;
   out_4501814603304434307[279] = 0;
   out_4501814603304434307[280] = 0;
   out_4501814603304434307[281] = 0;
   out_4501814603304434307[282] = 0;
   out_4501814603304434307[283] = 0;
   out_4501814603304434307[284] = 0;
   out_4501814603304434307[285] = 1;
   out_4501814603304434307[286] = 0;
   out_4501814603304434307[287] = 0;
   out_4501814603304434307[288] = 0;
   out_4501814603304434307[289] = 0;
   out_4501814603304434307[290] = 0;
   out_4501814603304434307[291] = 0;
   out_4501814603304434307[292] = 0;
   out_4501814603304434307[293] = 0;
   out_4501814603304434307[294] = 0;
   out_4501814603304434307[295] = 0;
   out_4501814603304434307[296] = 0;
   out_4501814603304434307[297] = 0;
   out_4501814603304434307[298] = 0;
   out_4501814603304434307[299] = 0;
   out_4501814603304434307[300] = 0;
   out_4501814603304434307[301] = 0;
   out_4501814603304434307[302] = 0;
   out_4501814603304434307[303] = 0;
   out_4501814603304434307[304] = 1;
   out_4501814603304434307[305] = 0;
   out_4501814603304434307[306] = 0;
   out_4501814603304434307[307] = 0;
   out_4501814603304434307[308] = 0;
   out_4501814603304434307[309] = 0;
   out_4501814603304434307[310] = 0;
   out_4501814603304434307[311] = 0;
   out_4501814603304434307[312] = 0;
   out_4501814603304434307[313] = 0;
   out_4501814603304434307[314] = 0;
   out_4501814603304434307[315] = 0;
   out_4501814603304434307[316] = 0;
   out_4501814603304434307[317] = 0;
   out_4501814603304434307[318] = 0;
   out_4501814603304434307[319] = 0;
   out_4501814603304434307[320] = 0;
   out_4501814603304434307[321] = 0;
   out_4501814603304434307[322] = 0;
   out_4501814603304434307[323] = 1;
}
void h_4(double *state, double *unused, double *out_215613725836168937) {
   out_215613725836168937[0] = state[6] + state[9];
   out_215613725836168937[1] = state[7] + state[10];
   out_215613725836168937[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5259038245445841829) {
   out_5259038245445841829[0] = 0;
   out_5259038245445841829[1] = 0;
   out_5259038245445841829[2] = 0;
   out_5259038245445841829[3] = 0;
   out_5259038245445841829[4] = 0;
   out_5259038245445841829[5] = 0;
   out_5259038245445841829[6] = 1;
   out_5259038245445841829[7] = 0;
   out_5259038245445841829[8] = 0;
   out_5259038245445841829[9] = 1;
   out_5259038245445841829[10] = 0;
   out_5259038245445841829[11] = 0;
   out_5259038245445841829[12] = 0;
   out_5259038245445841829[13] = 0;
   out_5259038245445841829[14] = 0;
   out_5259038245445841829[15] = 0;
   out_5259038245445841829[16] = 0;
   out_5259038245445841829[17] = 0;
   out_5259038245445841829[18] = 0;
   out_5259038245445841829[19] = 0;
   out_5259038245445841829[20] = 0;
   out_5259038245445841829[21] = 0;
   out_5259038245445841829[22] = 0;
   out_5259038245445841829[23] = 0;
   out_5259038245445841829[24] = 0;
   out_5259038245445841829[25] = 1;
   out_5259038245445841829[26] = 0;
   out_5259038245445841829[27] = 0;
   out_5259038245445841829[28] = 1;
   out_5259038245445841829[29] = 0;
   out_5259038245445841829[30] = 0;
   out_5259038245445841829[31] = 0;
   out_5259038245445841829[32] = 0;
   out_5259038245445841829[33] = 0;
   out_5259038245445841829[34] = 0;
   out_5259038245445841829[35] = 0;
   out_5259038245445841829[36] = 0;
   out_5259038245445841829[37] = 0;
   out_5259038245445841829[38] = 0;
   out_5259038245445841829[39] = 0;
   out_5259038245445841829[40] = 0;
   out_5259038245445841829[41] = 0;
   out_5259038245445841829[42] = 0;
   out_5259038245445841829[43] = 0;
   out_5259038245445841829[44] = 1;
   out_5259038245445841829[45] = 0;
   out_5259038245445841829[46] = 0;
   out_5259038245445841829[47] = 1;
   out_5259038245445841829[48] = 0;
   out_5259038245445841829[49] = 0;
   out_5259038245445841829[50] = 0;
   out_5259038245445841829[51] = 0;
   out_5259038245445841829[52] = 0;
   out_5259038245445841829[53] = 0;
}
void h_10(double *state, double *unused, double *out_3441907971896832773) {
   out_3441907971896832773[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3441907971896832773[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3441907971896832773[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_234910302982487780) {
   out_234910302982487780[0] = 0;
   out_234910302982487780[1] = 9.8100000000000005*cos(state[1]);
   out_234910302982487780[2] = 0;
   out_234910302982487780[3] = 0;
   out_234910302982487780[4] = -state[8];
   out_234910302982487780[5] = state[7];
   out_234910302982487780[6] = 0;
   out_234910302982487780[7] = state[5];
   out_234910302982487780[8] = -state[4];
   out_234910302982487780[9] = 0;
   out_234910302982487780[10] = 0;
   out_234910302982487780[11] = 0;
   out_234910302982487780[12] = 1;
   out_234910302982487780[13] = 0;
   out_234910302982487780[14] = 0;
   out_234910302982487780[15] = 1;
   out_234910302982487780[16] = 0;
   out_234910302982487780[17] = 0;
   out_234910302982487780[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_234910302982487780[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_234910302982487780[20] = 0;
   out_234910302982487780[21] = state[8];
   out_234910302982487780[22] = 0;
   out_234910302982487780[23] = -state[6];
   out_234910302982487780[24] = -state[5];
   out_234910302982487780[25] = 0;
   out_234910302982487780[26] = state[3];
   out_234910302982487780[27] = 0;
   out_234910302982487780[28] = 0;
   out_234910302982487780[29] = 0;
   out_234910302982487780[30] = 0;
   out_234910302982487780[31] = 1;
   out_234910302982487780[32] = 0;
   out_234910302982487780[33] = 0;
   out_234910302982487780[34] = 1;
   out_234910302982487780[35] = 0;
   out_234910302982487780[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_234910302982487780[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_234910302982487780[38] = 0;
   out_234910302982487780[39] = -state[7];
   out_234910302982487780[40] = state[6];
   out_234910302982487780[41] = 0;
   out_234910302982487780[42] = state[4];
   out_234910302982487780[43] = -state[3];
   out_234910302982487780[44] = 0;
   out_234910302982487780[45] = 0;
   out_234910302982487780[46] = 0;
   out_234910302982487780[47] = 0;
   out_234910302982487780[48] = 0;
   out_234910302982487780[49] = 0;
   out_234910302982487780[50] = 1;
   out_234910302982487780[51] = 0;
   out_234910302982487780[52] = 0;
   out_234910302982487780[53] = 1;
}
void h_13(double *state, double *unused, double *out_3310154103996342569) {
   out_3310154103996342569[0] = state[3];
   out_3310154103996342569[1] = state[4];
   out_3310154103996342569[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8471312070778174630) {
   out_8471312070778174630[0] = 0;
   out_8471312070778174630[1] = 0;
   out_8471312070778174630[2] = 0;
   out_8471312070778174630[3] = 1;
   out_8471312070778174630[4] = 0;
   out_8471312070778174630[5] = 0;
   out_8471312070778174630[6] = 0;
   out_8471312070778174630[7] = 0;
   out_8471312070778174630[8] = 0;
   out_8471312070778174630[9] = 0;
   out_8471312070778174630[10] = 0;
   out_8471312070778174630[11] = 0;
   out_8471312070778174630[12] = 0;
   out_8471312070778174630[13] = 0;
   out_8471312070778174630[14] = 0;
   out_8471312070778174630[15] = 0;
   out_8471312070778174630[16] = 0;
   out_8471312070778174630[17] = 0;
   out_8471312070778174630[18] = 0;
   out_8471312070778174630[19] = 0;
   out_8471312070778174630[20] = 0;
   out_8471312070778174630[21] = 0;
   out_8471312070778174630[22] = 1;
   out_8471312070778174630[23] = 0;
   out_8471312070778174630[24] = 0;
   out_8471312070778174630[25] = 0;
   out_8471312070778174630[26] = 0;
   out_8471312070778174630[27] = 0;
   out_8471312070778174630[28] = 0;
   out_8471312070778174630[29] = 0;
   out_8471312070778174630[30] = 0;
   out_8471312070778174630[31] = 0;
   out_8471312070778174630[32] = 0;
   out_8471312070778174630[33] = 0;
   out_8471312070778174630[34] = 0;
   out_8471312070778174630[35] = 0;
   out_8471312070778174630[36] = 0;
   out_8471312070778174630[37] = 0;
   out_8471312070778174630[38] = 0;
   out_8471312070778174630[39] = 0;
   out_8471312070778174630[40] = 0;
   out_8471312070778174630[41] = 1;
   out_8471312070778174630[42] = 0;
   out_8471312070778174630[43] = 0;
   out_8471312070778174630[44] = 0;
   out_8471312070778174630[45] = 0;
   out_8471312070778174630[46] = 0;
   out_8471312070778174630[47] = 0;
   out_8471312070778174630[48] = 0;
   out_8471312070778174630[49] = 0;
   out_8471312070778174630[50] = 0;
   out_8471312070778174630[51] = 0;
   out_8471312070778174630[52] = 0;
   out_8471312070778174630[53] = 0;
}
void h_14(double *state, double *unused, double *out_7393111422395348927) {
   out_7393111422395348927[0] = state[6];
   out_7393111422395348927[1] = state[7];
   out_7393111422395348927[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2176249813150469533) {
   out_2176249813150469533[0] = 0;
   out_2176249813150469533[1] = 0;
   out_2176249813150469533[2] = 0;
   out_2176249813150469533[3] = 0;
   out_2176249813150469533[4] = 0;
   out_2176249813150469533[5] = 0;
   out_2176249813150469533[6] = 1;
   out_2176249813150469533[7] = 0;
   out_2176249813150469533[8] = 0;
   out_2176249813150469533[9] = 0;
   out_2176249813150469533[10] = 0;
   out_2176249813150469533[11] = 0;
   out_2176249813150469533[12] = 0;
   out_2176249813150469533[13] = 0;
   out_2176249813150469533[14] = 0;
   out_2176249813150469533[15] = 0;
   out_2176249813150469533[16] = 0;
   out_2176249813150469533[17] = 0;
   out_2176249813150469533[18] = 0;
   out_2176249813150469533[19] = 0;
   out_2176249813150469533[20] = 0;
   out_2176249813150469533[21] = 0;
   out_2176249813150469533[22] = 0;
   out_2176249813150469533[23] = 0;
   out_2176249813150469533[24] = 0;
   out_2176249813150469533[25] = 1;
   out_2176249813150469533[26] = 0;
   out_2176249813150469533[27] = 0;
   out_2176249813150469533[28] = 0;
   out_2176249813150469533[29] = 0;
   out_2176249813150469533[30] = 0;
   out_2176249813150469533[31] = 0;
   out_2176249813150469533[32] = 0;
   out_2176249813150469533[33] = 0;
   out_2176249813150469533[34] = 0;
   out_2176249813150469533[35] = 0;
   out_2176249813150469533[36] = 0;
   out_2176249813150469533[37] = 0;
   out_2176249813150469533[38] = 0;
   out_2176249813150469533[39] = 0;
   out_2176249813150469533[40] = 0;
   out_2176249813150469533[41] = 0;
   out_2176249813150469533[42] = 0;
   out_2176249813150469533[43] = 0;
   out_2176249813150469533[44] = 1;
   out_2176249813150469533[45] = 0;
   out_2176249813150469533[46] = 0;
   out_2176249813150469533[47] = 0;
   out_2176249813150469533[48] = 0;
   out_2176249813150469533[49] = 0;
   out_2176249813150469533[50] = 0;
   out_2176249813150469533[51] = 0;
   out_2176249813150469533[52] = 0;
   out_2176249813150469533[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5698892601775144333) {
  err_fun(nom_x, delta_x, out_5698892601775144333);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2433924394267411465) {
  inv_err_fun(nom_x, true_x, out_2433924394267411465);
}
void pose_H_mod_fun(double *state, double *out_4061090763562943725) {
  H_mod_fun(state, out_4061090763562943725);
}
void pose_f_fun(double *state, double dt, double *out_7838812159663297288) {
  f_fun(state,  dt, out_7838812159663297288);
}
void pose_F_fun(double *state, double dt, double *out_4501814603304434307) {
  F_fun(state,  dt, out_4501814603304434307);
}
void pose_h_4(double *state, double *unused, double *out_215613725836168937) {
  h_4(state, unused, out_215613725836168937);
}
void pose_H_4(double *state, double *unused, double *out_5259038245445841829) {
  H_4(state, unused, out_5259038245445841829);
}
void pose_h_10(double *state, double *unused, double *out_3441907971896832773) {
  h_10(state, unused, out_3441907971896832773);
}
void pose_H_10(double *state, double *unused, double *out_234910302982487780) {
  H_10(state, unused, out_234910302982487780);
}
void pose_h_13(double *state, double *unused, double *out_3310154103996342569) {
  h_13(state, unused, out_3310154103996342569);
}
void pose_H_13(double *state, double *unused, double *out_8471312070778174630) {
  H_13(state, unused, out_8471312070778174630);
}
void pose_h_14(double *state, double *unused, double *out_7393111422395348927) {
  h_14(state, unused, out_7393111422395348927);
}
void pose_H_14(double *state, double *unused, double *out_2176249813150469533) {
  H_14(state, unused, out_2176249813150469533);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
