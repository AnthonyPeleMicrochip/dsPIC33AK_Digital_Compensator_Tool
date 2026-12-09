/* 
 * File:   user_definitions.h
 * Author: tony
 *
 * Created on October 14, 2025, 3:56 PM
 */

#ifndef USER_DEFINITIONS_H
#define	USER_DEFINITIONS_H

#include "mcc_generated_files/pwm_hs/pwm_hs_types.h"


#ifdef	__cplusplus
extern "C" {
#endif

/**********************/    
/* ADC USER CONSTANTS */
/**********************/    
#define ADC_RESOLUTION          12                                             // ADC number of bits
#define ADC_VREF                (float) 3.3                                    // ADC Vdd voltage reference in V
    
/* ADC MACROS */
#define ADC_TICK                (float) (ADC_VREF / (1 << ADC_RESOLUTION))     // ADC tick voltage value in V

/***********************/    
/* BUCK USER CONSTANTS */
/***********************/
#define BUCK_VOUT               (float) 3.3                                    // Buck output voltage in V
#define BUCK_VOUT_SENSE_GAIN    (float) 0.5                                    // Resistive divider gain for buck Vout sense to ADC input V/V
#define BUCK_VIN_NOM            (float) 9                                      // Nominal Buck input voltage
#define BUCK_VIN_SENSE_GAIN     (float) 0.1282051                              // Resistive divider gain for buck Vin sense to ADC input V/V
    

/* BUCK MACROS */
#define BUCK_VOUT_SENSE         (float) (BUCK_VOUT * BUCK_VOUT_SENSE_GAIN)     // ADC input voltage in V for Buck Vout expected
#define BUCK_VOUT_ADC           (uint32_t) (BUCK_VOUT_SENSE / ADC_TICK)        // ADC value for Buck Vout expected
#define BUCK_VIN_SENSE         (float) (BUCK_VOUT * BUCK_VIN_SENSE_GAIN)      // ADC input voltage in V for Buck Vin expected
#define BUCK_VIN_ADC            (uint32_t) (BUCK_VIN_SENSE / ADC_TICK)         // ADC value for Buck Vin expected

    
/***********************/    
/* PWM USER CONSTANTS */
/***********************/
#define PWM_PGX_CLK             (float) 800e6                                  // PWM PGx Clock set @ 800MHz as per MCC config
#define PWM_FREQ                (float) 500e3                                  // PWM frequency setting in Hz
#define PWM_DC_MIN              (float) 0.05                                   // Minimum PWM duty cycle in {0-1} range
#define PWM_DC_MAX              (float) 0.80                                   // Maximum PWM duty cycle in {0-1} range
#define PWM_DT_LOW              (float) 60e-9                                  // Dead time in low state in s
#define PWM_DT_HIGH             (float) 20e-9                                  // Dead time in high state in s
#define PWM_TRIGA               (float) 1.2e-6                                 // PWM Trigger A placement in s
#define PWM_TRIGB               (float) 1.6e-6                                 // PWM Trigger B placement in s
    
/* PWM MACROS */
#define PWM_PG1_PER             (uint32_t) (((16 * PWM_PGX_CLK)/PWM_FREQ) - 16) // PWM PER register calculation (period)
#define PWM_PG1_DC_MIN          (uint32_t) ((PWM_PG1_PER + 16) * PWM_DC_MIN)    // PWM Duty cycle min
#define PWM_PG1_DC_MAX          (uint32_t) ((PWM_PG1_PER + 16) * PWM_DC_MAX)    // PWM Duty cycle max
#define PWM_PG1_TRIGA           (uint32_t) (16 * PWM_PGX_CLK * PWM_TRIGA)       // PWM TRIGA placement
#define PWM_PG1_TRIGB           (uint32_t) (16 * PWM_PGX_CLK * PWM_TRIGB)       // PWM TRIGB placement
#define PWM_PG1_DTH             (uint32_t) (16 * PWM_PGX_CLK * PWM_DT_HIGH)     // PWM High state dead time setting
#define PWM_PG1_DTL             (uint32_t) (16 * PWM_PGX_CLK * PWM_DT_LOW)      // PWM Low state dead time setting    
#define PWM_PG1_DT              (uint32_t) ((PWM_PG1_DTH << 16) + PWM_PG1_DTL)  // PWM Dead timings register setting (DTH is MSB, DTL is LSB)   
    
/***********************/    
/* PTERM MACROSS */
/***********************/
#define EXPECTED_DUTY           (float) (BUCK_VOUT / BUCK_VIN_NOM)              // expected Duty cycle for 9V input and 3.3V output
#define PWM_EXPECTED_DC         (uint32_t) ((PWM_PG1_PER + 16) * EXPECTED_DUTY) // expected DC register value for 9V input and 3.3V output
#define VOUT_SENSE_TO_DC_GAIN   (float) (PWM_EXPECTED_DC / BUCK_VOUT_ADC)       // Vout to PWM Gain without compensator
#define PTERM_GAIN              (float) (1/VOUT_SENSE_TO_DC_GAIN)               // Unity Gain PTERM to be applied for Plan measure
    
#ifdef	__cplusplus
}
#endif

#endif	/* USER_DEFINITIONS_H */

