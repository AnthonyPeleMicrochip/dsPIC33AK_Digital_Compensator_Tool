/*
� [2025] Microchip Technology Inc. and its subsidiaries.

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
#include "mcc_generated_files/cmp/cmp1.h"
#include <stdio.h>
#include <string.h>
#include <dsp.h>
#include "dpsk4_buck_float_vcomp.h"


/* FLOAT CONSTANTS ************************************************************/
/* VIN SETTINGS */
#define VIN_TH_ON_ADC_VALUE     (int32_t)( 6.5   * AD5CH1_VIN_SCALE )               // Switch-on threshold: 6.5 V
#define VIN_TH_OFF_ADC_VALUE    (int32_t)( 5.5   * AD5CH1_VIN_SCALE )               // Switch-off (undervoltage): 5.5V

/* BUCK OUPUT SETTINGS */
#define BUCK_VOUT_NOM           (float) 3.3                                         // Buck output voltage nominal value in V (Float))
#define BUCK_VOUT_SENSE_GAIN    (float) 0.5                                         // ADC input voltage gain for Buck output voltage sense
#define BUCK_VOUT_NOM_SENSE_ADC (float) (BUCK_VOUT_NOM * BUCK_VOUT_SENSE_GAIN)      // Expected ADC input voltage at nominal Buck output voltage
#define VBUCK_RAMP              (float) 1e-3                                       // soft start ramp: 10 mV/ms (in V))

/* ADC SETTINGS */
#define ADC_VDD                 (float) 3.3                                         // ADC Vdd value
#define ADC_NB_BITS             (uint32_t) 12                                       // ADC conversion number of bits
#define ADC_FULL_SCALE          (uint32_t) ((1 << ADC_NB_BITS)-1)                   // ADC numerical full scale
#define ADC_TICK                (float) (ADC_VDD / ADC_FULL_SCALE)                  // ADC voltage for 1 bit change (resolution in V)

/* GAINS AND SCALING SETTINGS */
#define AD5CH1_VIN_SCALE   (float)( 1.0/8.0 * ADC_FULL_SCALE/ADC_VDD ) // Input voltage: 155 digits/V
#define AD5CH0_VBUCK_SCALE (float)( 1.0/2.0 * ADC_FULL_SCALE/ADC_VDD ) // Buck output voltage: 620 ticks/V

/* GLOBAL VARIABLES ************************************************************/
uint32_t adc_vin = 0;    // Scaling: 155.1 steps/V
uint32_t adc_vbuck = 0;  // Scaling: 620.5 steps/V
float ref_vbuck = 0;  // Scaling: 620.5 steps/V
float vout = 0;
float duty = 0;
uint32_t DutyRegister = 0;
float vout_before_adc_in = 0;
volatile uint32_t temp_var = 0;
bool down_sampling_flag = true; // Flag used to run compensation each 2 interrupts

void TMR1_Int(void) 
{
    static uint32_t led_tmr = 0;
    static int fsm_state = 0;
    static int start_tmr = 0;
    static int err_tmr = 0;
    // blink LED @ 1Hz
    if(++led_tmr>=500) {
        led_tmr = 0;
        DBGLED_Toggle();
    }

    switch(fsm_state) {
        // STATE 0 Checks input voltage is high enough for 2s at least to start up
        case 0: // State 0: wait for Vin>threshold (delay time)
            ref_vbuck = 0;
            err_tmr = 0;
            if(adc_vin<VIN_TH_ON_ADC_VALUE) {
                start_tmr = 0;
            } else if(++start_tmr>2000) {
                fsm_state = 1;
            }
        break;
        // STATE 1 is when input voltage is high enough, ramping up reference for soft start
        case 1: // State 1: ramp up buck reference value (soft start)
           if(ref_vbuck < BUCK_VOUT_NOM_SENSE_ADC) {

               ref_vbuck = ref_vbuck + VBUCK_RAMP;
           }
           else
           {
               Nop();
               Nop();
               Nop();
               
           }
           if((adc_vin<VIN_TH_OFF_ADC_VALUE)||(err_tmr>1000)) { // low input voltage OR error for >200ms 
               start_tmr = 0;
               fsm_state = 0;
           }
        break;
    }
}

void AD5CH0_Int(enum ADC5_CHANNEL channel, uint32_t adcVal)
{
    if (down_sampling_flag)
    {
        DBGPIN_SetHigh();
        vout  = (float) (AD5CH0DATA * ADC_TICK);
        // Update() applies the duty cycle clamps from the controller Limits object
        *dpsk4_buck_float_vcomp.Ports.Target.handle = dpsk4_buck_float_vcomp_Update(&dpsk4_buck_float_vcomp);
        PG1DC = (uint32_t) (*(dpsk4_buck_float_vcomp.Ports.Target.handle) * PG1PER);
        //PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,(DutyRegister >> 1) + (PG1PER >> 1));
        //PG1DC = DutyRegister;
    
        /*if (duty < 0.0) duty = 0.1;
        if (duty > 0.5) duty = 0.8;
        PG1DC = (uint32_t)(duty * PG1PER);
        PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,(PG1DC >> 1) + (PG1PER >> 1));
        //while (PG1STATbits.UPDATE == 1);*/
        DBGPIN_SetLow();
        //CMP1_DACDataWrite(AD5CH0DATA);
        CMP1_DACDataWrite(AD5CH0DATA);
        DAC1CONbits.UPDREQ = 1;
        while (DAC1CONbits.UPDATE);
        adc_vbuck = AD5CH0DATA;
        adc_vin = AD5CH1DATA;
    };
    down_sampling_flag = !down_sampling_flag;
}

/*
    Main application
*/

int main(void)
{
    
    SYSTEM_Initialize();
    
    // Setting up ADC Trigger within PWM period
    adc_vin = (uint32_t) (PG1PER >> 1);
    //PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,(PG1PER >> 1));
    //PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,5120); 
    //PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,15862);
    PWM_HS_TriggerACompareValueSet(PWM_GENERATOR_1,10000);
    PWM_HS_TriggerBCompareValueSet(PWM_GENERATOR_1,5120);
    CMP1_DACEnable();
    
    // Load coefficients, clear histories and connect the filter arrays
    dpsk4_buck_float_vcomp_Initialize(&dpsk4_buck_float_vcomp);

    // Feedback, reference and duty cycle limits
    dpsk4_buck_float_vcomp.Ports.ControlReference.handle = &ref_vbuck;
    dpsk4_buck_float_vcomp.Ports.ControlReference.Gain = 1.0f;
    dpsk4_buck_float_vcomp.Ports.ControlReference.Offset = 0.0f;
    dpsk4_buck_float_vcomp.Ports.Source.handle = &vout;
    dpsk4_buck_float_vcomp.Ports.Source.Gain = 1.0f;
    dpsk4_buck_float_vcomp.Ports.Source.Offset = 0.0f;
    dpsk4_buck_float_vcomp.Ports.Target.handle = &duty;
    dpsk4_buck_float_vcomp.Ports.Target.Gain = 1.0f;
    dpsk4_buck_float_vcomp.Ports.Target.Offset = 0.0f;
    dpsk4_buck_float_vcomp.Limits.MinOutput = 0.1f;
    dpsk4_buck_float_vcomp.Limits.MaxOutput = 0.8f;

    // Start the control loop
    dpsk4_buck_float_vcomp.Status.bits.Enable = true;
    
    
    ADC5_Result32BitChannelCallbackRegister(&AD5CH0_Int);
    TMR1_TimeoutCallbackRegister(&TMR1_Int);
    
    while(1)
    {
        Nop();
        vout_before_adc_in = vout / BUCK_VOUT_SENSE_GAIN;
        Nop();
    }    
}