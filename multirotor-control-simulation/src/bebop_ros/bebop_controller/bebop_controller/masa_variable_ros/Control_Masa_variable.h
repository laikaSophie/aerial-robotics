#ifndef CONTROL_MASA_VARIABLE_H
#define CONTROL_MASA_VARIABLE_H

#include "Control_Masa_variable_types.h"
#include "rtwtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * x = [p(3), v_fisica(3), q(wxyz)(4), omega_body(3), mhat(1)]
 * p_d, v_d y a_d son referencias en el marco global.
 */
void Control_Masa_variable(double t,
                           const double x[14],
                           const double p_d[3],
                           const double v_d[3],
                           const double a_d[3],
                           double dx[14],
                           struct0_T *ctrl);

#ifdef __cplusplus
}
#endif

#endif
