/*
© [2025] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/system/pins.h"
#include "mcc_generated_files/pwm_hs/pwm.h"
#include "mcc_generated_files/adc/adc5.h"
#include "mcc_generated_files/timer/tmr1.h"
#include "user_definitions.h"
#include "dpsk4_buck_q31_vcomp.h"



// Define Global Variables:
uint32_t tempint = 0;
uint32_t adc_vin = 0;    // Scaling: 155.1 steps/V
uint32_t adc_vbuck = 0;  // Scaling: 620.5 steps/V
uint32_t ref_vbuck = 0;  // Scaling: 620.5 steps/V
float vout_buck = 0;     // Buck output voltage in float format
float vin_buck = 0;      // Buck input voltage in float format
float duty_cycle = 0;    // Buck duty cycle value in float format
bool down_sampling_flag = true; // Flag used to run compensation each 2 interrupts

// Add Defines for Hardware Properties
#define ADC_VIN_SCALE   (float)( BUCK_VIN_SENSE_GAIN / ADC_TICK ) // Input voltage: 155 digits/V
#define ADC_VBUCK_SCALE (float)( BUCK_VOUT_SENSE_GAIN / ADC_TICK ) // Buck output voltage: 620 ticks/V

#define VIN_TH_ON  (int32_t)( BUCK_VIN_THRESHOLD_ON * ADC_VIN_SCALE )   // Switch-on threshold: 6.5 V
#define VIN_TH_OFF (int32_t)( BUCK_VIN_THRESHOLD_OFF * ADC_VIN_SCALE )   // Switch-off (undervoltage) 												  // threshold: 5.5 V
#define VBUCK_REF  (int32_t)( BUCK_VOUT_NOM * ADC_VBUCK_SCALE ) // Output voltage set value: 3.3 V
#define VBUCK_DREF (int32_t)( 0.5 * ADC_VBUCK_SCALE ) // max. output voltage error: 200 mV
#define VBUCK_RAMP (int32_t)( 100e-3 * ADC_VBUCK_SCALE ) // soft start ramp: 10 mV/ms

// dpsk4_buck_q31_vcomp_coefficients and dpsk4_buck_q31_vcomp_histories are defined in dpsk4_buck_q31_vcomp.c (compensator tool v2.3)
//volatile VCOMP_CONTROL_LOOP_COEFFICIENTS_t __attribute__((space(xmemory), near)) vComp_coefficients; // A/B-Coefficients
//volatile VCOMP_CONTROL_LOOP_HISTORIES_t __attribute__((space(ymemory), near)) vComp_histories; // Control/Error Histories


void TMR1_Int(void) 
{
    static uint32_t led_tmr = 0;
    static int fsm_state = 0;
    static int start_tmr = 0;
    static int err_tmr = 0;

    // blink LED @ 1Hz
    if(++led_tmr>=500) 
    {
        led_tmr = 0;
        DBGLED_Toggle();
    }
    
    // Soft PWM Duty Cycle Ramp-Up
    // output voltage supervision, increment error timer if voltage is too low  
    err_tmr = (ref_vbuck-adc_vbuck)>VBUCK_DREF ? err_tmr+1 : 0;

    switch(fsm_state) 
    {
        case 0: // State 0: wait for Vin>threshold (delay time)
            ref_vbuck = 0;
            err_tmr = 0;
            if(adc_vin<VIN_TH_ON) 
            {
                start_tmr = 0;
            } 
            else if(++start_tmr>2000) 
            {
                fsm_state = 1;
            }
            break;  
        case 1: // State 1: ramp up buck reference value (soft start)
            if(ref_vbuck < VBUCK_REF) 
            {
               if (ref_vbuck > VBUCK_REF)
               { ref_vbuck = ref_vbuck; }
               ref_vbuck += 1; //VBUCK_RAMP;
            } 
            break;
    }
}

void AD5CH0_Int(enum ADC5_CHANNEL channel, uint32_t adcVal)
{
    if (down_sampling_flag)
    {
        DBGPIN_Toggle();
        adc_vin = AD5CH1DATA;
        adc_vbuck = AD5CH0DATA;
    
        dpsk4_buck_q31_vcomp_Update(&dpsk4_buck_q31_vcomp);
        DBGPIN_Toggle();
    };
    down_sampling_flag = !down_sampling_flag;
}

void CONTROL_Initialize(void)
{
    // initialize compensator
    dpsk4_buck_q31_vcomp_Initialize(&dpsk4_buck_q31_vcomp);
    dpsk4_buck_q31_vcomp.Ports.Source.handle = &adc_vbuck;
    dpsk4_buck_q31_vcomp.Ports.Target.handle = &PG1DC;
    dpsk4_buck_q31_vcomp.Ports.ControlReference.handle = &ref_vbuck;
    dpsk4_buck_q31_vcomp.Limits.MinOutput = PWM_PG1_DC_MIN;
    dpsk4_buck_q31_vcomp.Limits.MaxOutput = PWM_PG1_DC_MAX;
}

/*
    Main application
*/
int main(void)
{
    SYSTEM_Initialize();
    
    CORCONbits.IF = 0;      // Multiplications are executed in fractional mode
    CORCONbits.US = 0;      // Multiplications are executed in signed mode
    CORCONbits.RND = 0;     // Rounding logic operates in unbiased mode
    CORCONbits.ACCSAT = 0;  // Accumulator in 1.31 saturation mode
    CORCONbits.SATA = 1;    // Enable saturation for accumulator A
    CORCONbits.SATB = 1;    // Enable saturation for accumulator B
    CORCONbits.SATDW = 1;   // Enable saturation for data write back
    
    CONTROL_Initialize();
    
    // Setting up ADC Trigger within PWM period
    PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1, PWM_PG1_TRIGA); // See User definitions header file
    PWM_HS_TriggerBCompareValueSet(PWM_GENERATOR_1, PWM_PG1_TRIGB); // See User definitions header file
    
    ADC5_Result32BitChannelCallbackRegister(&AD5CH0_Int);
    TMR1_TimeoutCallbackRegister(&TMR1_Int);
    
    dpsk4_buck_q31_vcomp.Status.bits.Enable = true;
    
    while(1)
    {
        vout_buck = (float) ( AD5CH0DATA / ADC_VBUCK_SCALE );
        vin_buck = (float) ( AD5CH1DATA / ADC_VIN_SCALE );
        duty_cycle = (float) (( (float) PG1DC / (float) PG1PER ) * 100 ); 
    }    
}