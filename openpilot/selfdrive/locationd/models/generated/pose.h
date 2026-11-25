#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5698892601775144333);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2433924394267411465);
void pose_H_mod_fun(double *state, double *out_4061090763562943725);
void pose_f_fun(double *state, double dt, double *out_7838812159663297288);
void pose_F_fun(double *state, double dt, double *out_4501814603304434307);
void pose_h_4(double *state, double *unused, double *out_215613725836168937);
void pose_H_4(double *state, double *unused, double *out_5259038245445841829);
void pose_h_10(double *state, double *unused, double *out_3441907971896832773);
void pose_H_10(double *state, double *unused, double *out_234910302982487780);
void pose_h_13(double *state, double *unused, double *out_3310154103996342569);
void pose_H_13(double *state, double *unused, double *out_8471312070778174630);
void pose_h_14(double *state, double *unused, double *out_7393111422395348927);
void pose_H_14(double *state, double *unused, double *out_2176249813150469533);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}