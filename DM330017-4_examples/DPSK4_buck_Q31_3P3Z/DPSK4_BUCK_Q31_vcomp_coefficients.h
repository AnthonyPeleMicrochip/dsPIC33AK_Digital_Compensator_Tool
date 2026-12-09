#ifndef DPSK4_BUCK_Q31_VCOMP_H
#define DPSK4_BUCK_Q31_VCOMP_H

/***************************************************************************************
* DSP COEFFICIENT HEADER FILE
*
* Generated file. Manual edits may be overwritten.
* Generated at: 2026-12-07T21:43:40+01:00
* Source configuration: dpsk4_buck_Q31_vcomp.json
* Compensator: dpsk4_buck_Q31_vcomp
* Description: 3P3Z Buck Voltage Compensator for DPSK4, for Q31 Fixed point format
* Filter type: 3P3Z
* Version: 1.0.0
* Author: Anthony PELE - M24683
* Company: Microchip Technology Inc.
*
* FILTER PARAMETERS
* Coefficient format: Q31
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
*   u(n) = POST_SCALER(SHIFT_A(y_A(n)) + SHIFT_B(y_B(n)))
*   POST_SCALER is applied after the A and B accumulators are summed.
*
*   e(n) = (reference(n) - source(n)) << PRE_SHIFT
*
* POLES AND ZEROS
*   fP0 integrator pole frequency [Hz]: 90.0
*   fZ1 zero frequency [Hz]: 2551.0
*   fZ2 zero frequency [Hz]: 3827.0
*   fP1 pole frequency [Hz]: 80000.0
*   fP2 pole frequency [Hz]: 170000.0
****************************************************************************************/
// DSP IIR Filter Coefficients for Compensator: dpsk4_buck_Q31_vcomp in Q31 format 
#define DPSK4_BUCK_Q31_VCOMP_A1                          (int32_t) 0x51494F7C  // original: 0.635049758671091, shifted: 0.635049758671091, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_A2                          (int32_t) 0x2E97414C  // original: 0.36399093867168936, shifted: 0.36399093867168936, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_A3                          (int32_t) 0x001F6F36  // original: 0.0009593026572195627, shifted: 0.0009593026572195627, quantization error: -0.000037%
#define DPSK4_BUCK_Q31_VCOMP_B0                          (int32_t) 0x455E9644  // original: 0.2709745328949336, shifted: 0.5419490657898672, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_B1                          (int32_t) 0xC54E5091  // original: -0.22927376240785494, shifted: -0.4585475248157099, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_B2                          (int32_t) 0xBB06A74C  // original: -0.2694297255949458, shifted: -0.5388594511898916, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_B3                          (int32_t) 0x3B16ED00  // original: 0.23081856970784273, shifted: 0.46163713941568546, quantization error: -0.000000%
#define DPSK4_BUCK_Q31_VCOMP_A_TERMS_BIT_SHIFT_SCALING   (int32_t) 0  // Common Bit Shift Scaling for A Terms
#define DPSK4_BUCK_Q31_VCOMP_B_TERMS_BIT_SHIFT_SCALING   (int32_t) 1  // Common Bit Shift Scaling for B Terms



#endif   //DPSK4_BUCK_Q31_VCOMP_H
