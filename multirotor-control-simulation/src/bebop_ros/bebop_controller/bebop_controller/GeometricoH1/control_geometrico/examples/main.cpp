//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: main.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 12:00:35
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
#include "control_geometrico.h"
#include "control_geometrico_initialize.h"
#include "control_geometrico_terminate.h"
#include "rt_nonfinite.h"

// Function Declarations
static void argInit_3x1_real_T(double result[3]);

static void argInit_4x1_real_T(double result[4]);

static boolean_T argInit_boolean_T();

static double argInit_real_T();

// Function Definitions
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
// Arguments    : double result[4]
// Return Type  : void
//
static void argInit_4x1_real_T(double result[4])
{
  // Loop over the array to initialize each element.
  for (int idx0{0}; idx0 < 4; idx0++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[idx0] = argInit_real_T();
  }
}

//
// Arguments    : void
// Return Type  : boolean_T
//
static boolean_T argInit_boolean_T()
{
  return false;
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
  control_geometrico_initialize();
  // Invoke the entry-point functions.
  // You can call entry-point functions multiple times.
  main_control_geometrico();
  // Terminate the application.
  // You do not need to do this more than one time.
  control_geometrico_terminate();
  return 0;
}

//
// Arguments    : void
// Return Type  : void
//
void main_control_geometrico()
{
  double dv[4];
  double p_tmp[3];
  double tau[3];
  double T;
  // Initialize function 'control_geometrico' input arguments.
  // Initialize function input argument 'p'.
  argInit_3x1_real_T(p_tmp);
  // Initialize function input argument 'v'.
  // Initialize function input argument 'q'.
  // Initialize function input argument 'w'.
  // Call the entry-point 'control_geometrico'.
  argInit_4x1_real_T(dv);
  control_geometrico(argInit_real_T(), p_tmp, p_tmp, dv, p_tmp,
                     argInit_boolean_T(), &T, tau);
}

//
// File trailer for main.cpp
//
// [EOF]
//
