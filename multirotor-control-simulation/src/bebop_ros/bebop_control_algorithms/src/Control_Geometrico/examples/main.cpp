//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: main.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 09-Nov-2026 12:28:48
//

/*************************************************************************/
/* This automatically generated example C++ main file shows how to call  */
/* entry-point functions that MATLAB Coder generated. You must customize */
/* this file for your application. Do not modify this file directly.     */
/* Instead, make a copy of this file, modify it, and integrate it into   */
/* your development environment.                                         */
/*                                                                       */
/* This file initializes entry-point function arguments to a default     */
/* size and value before calling the entry-point functions. It does      */
/* not store or use any values returned from the entry-point functions.  */
/* If necessary, it does pre-allocate memory for returned values.        */
/* You can use this file as a starting point for a main function that    */
/* you can deploy in your application.                                   */
/*                                                                       */
/* After you copy the file, and before you deploy it, you must make the  */
/* following changes:                                                    */
/* * For variable-size function arguments, change the example sizes to   */
/* the sizes that your application requires.                             */
/* * Change the example values of function arguments to the values that  */
/* your application requires.                                            */
/* * If the entry-point functions return values, store these values or   */
/* otherwise use them as required by your application.                   */
/*                                                                       */
/*************************************************************************/

// Include Files
#include "main.h"
#include "Control_Geometrico.h"
#include "Control_Geometrico_initialize.h"
#include "Control_Geometrico_terminate.h"
#include "rt_nonfinite.h"

// Function Declarations
static void argInit_14x1_real_T(double result[14]);

static void argInit_3x1_real_T(double result[3]);

static double argInit_real_T();

// Function Definitions
//
// Arguments    : double result[14]
// Return Type  : void
//
static void argInit_14x1_real_T(double result[14])
{
  // Loop over the array to initialize each element.
  for (int idx0{0}; idx0 < 14; idx0++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[idx0] = argInit_real_T();
  }
}

//
// Arguments    : double result[3]
// Return Type  : void
//
static void argInit_3x1_real_T(double result[3])
{
  // Loop over the array to initialize each element.
  for (int idx0{0}; idx0 < 3; idx0++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[idx0] = argInit_real_T();
  }
}

//
// Arguments    : void
// Return Type  : double
//
static double argInit_real_T()
{
  return 0.0;
}

//
// Arguments    : int argc
//                char **argv
// Return Type  : int
//
int main(int, char **)
{
  // Initialize the application.
  // You do not need to do this more than one time.
  Control_Geometrico_initialize();
  // Invoke the entry-point functions.
  // You can call entry-point functions multiple times.
  main_Control_Geometrico();
  // Terminate the application.
  // You do not need to do this more than one time.
  Control_Geometrico_terminate();
  return 0;
}

//
// Arguments    : void
// Return Type  : void
//
void main_Control_Geometrico()
{
  double info[17];
  double dv[14];
  double u[4];
  double pd_tmp[3];
  double dm;
  // Initialize function 'Control_Geometrico' input arguments.
  // Initialize function input argument 'x'.
  // Initialize function input argument 'pd'.
  argInit_3x1_real_T(pd_tmp);
  // Initialize function input argument 'vd'.
  // Initialize function input argument 'ad'.
  // Call the entry-point 'Control_Geometrico'.
  argInit_14x1_real_T(dv);
  Control_Geometrico(dv, pd_tmp, pd_tmp, pd_tmp, u, &dm, info);
}

//
// File trailer for main.cpp
//
// [EOF]
//
