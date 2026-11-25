#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_5225846884500250932);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_17646364822389340);
void car_H_mod_fun(double *state, double *out_464112688703392859);
void car_f_fun(double *state, double dt, double *out_6328368094539442431);
void car_F_fun(double *state, double dt, double *out_164089853412881591);
void car_h_25(double *state, double *unused, double *out_9055576626463309315);
void car_H_25(double *state, double *unused, double *out_7457225344270466946);
void car_h_24(double *state, double *unused, double *out_1087094324748941520);
void car_H_24(double *state, double *unused, double *out_3571127095762157777);
void car_h_30(double *state, double *unused, double *out_5292864148966870437);
void car_H_30(double *state, double *unused, double *out_2929529014142858748);
void car_h_26(double *state, double *unused, double *out_4310780055631572325);
void car_H_26(double *state, double *unused, double *out_3715722025396410722);
void car_h_27(double *state, double *unused, double *out_985510627602015648);
void car_H_27(double *state, double *unused, double *out_754765702342433837);
void car_h_29(double *state, double *unused, double *out_8152206657081835534);
void car_H_29(double *state, double *unused, double *out_3439760358457250932);
void car_h_28(double *state, double *unused, double *out_6723238666617515161);
void car_H_28(double *state, double *unused, double *out_1642638658612279642);
void car_h_31(double *state, double *unused, double *out_9115973384961736412);
void car_H_31(double *state, double *unused, double *out_3089513923163059246);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}