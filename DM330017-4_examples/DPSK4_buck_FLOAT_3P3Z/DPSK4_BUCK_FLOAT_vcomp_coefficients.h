#ifndef DPSK4_BUCK_FLOAT_VCOMP_H
#define DPSK4_BUCK_FLOAT_VCOMP_H

/***************************************************************************************
* DSP COEFFICIENT HEADER FILE
*
* Generated file. Manual edits may be overwritten.
* Generated at: 2026-12-08T16:59:43+01:00
* Source configuration: dpsk4_buck_float_vcomp.json
* Compensator: dpsk4_buck_float_vcomp
* Description: 3P3Z Buck Voltage Compensator for DPSK4, for floating point format
* Filter type: 3P3Z
* Version: 1.0.0
* Author: Anthony PELE - M24683
* Company: Microchip Technology Inc.
*
* FILTER PARAMETERS
* Coefficient format: FLOAT
* Sampling frequency [Hz]: 250000
*
* LINEAR DIFFERENCE EQUATION
*
* Transfer function:
*
*   H(z) = (B0 + B1*z^-1 + B2*z^-2 + B3*z^-3) / (1 + A1*z^-1 + A2*z^-2 + A3*z^-3)
*
* Mathematical LDE:
*   u(n) = B0*e(n) + B1*e(n-1) + B2*e(n-2) + B3*e(n-3) - A1*u(n-1) - A2*u(n-2) - A3*u(n-3)
*
* DSP implementation:
*   A_dsp(k) = -A(k)
*   The generated A coefficients are sign-adjusted so the DSP can use
*   multiply-accumulate and add operations only.
*
*   y_A(n) = A1*u(n-1) + A2*u(n-2) + A3*u(n-3)
*   y_B(n) = B0*e(n) + B1*e(n-1) + B2*e(n-2) + B3*e(n-3)
*
*   u(n) = y_A(n) + y_B(n)
*
* POLES AND ZEROS
*   fP0 integrator pole frequency [Hz]: 1200.0
*   fZ1 zero frequency [Hz]: 2551.0
*   fZ2 zero frequency [Hz]: 3827.0
*   fP1 pole frequency [Hz]: 80000.0
*   fP2 pole frequency [Hz]: 170000.0
****************************************************************************************/
// DSP IIR Filter Coefficients for Compensator: dpsk4_buck_float_vcomp in FLOAT format 
#define DPSK4_BUCK_FLOAT_VCOMP_A1                        (float) 0.635049759
#define DPSK4_BUCK_FLOAT_VCOMP_A2                        (float) 0.363990939
#define DPSK4_BUCK_FLOAT_VCOMP_A3                        (float) 0.000959302657
#define DPSK4_BUCK_FLOAT_VCOMP_B0                        (float) 3.61299377
#define DPSK4_BUCK_FLOAT_VCOMP_B1                        (float) -3.0569835
#define DPSK4_BUCK_FLOAT_VCOMP_B2                        (float) -3.59239634
#define DPSK4_BUCK_FLOAT_VCOMP_B3                        (float) 3.07758093


#endif   //DPSK4_BUCK_FLOAT_VCOMP_H
