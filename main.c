/* ========================================
 * ECE302: Speed Control
 * Artemis Veizi and Kasey Shashaty
 * ========================================
*/
#include <stdio.h>
#include "project.h"

// HALL SENSOR SPEED CALCULATIONS
int hallPass = 0;
uint16 hallTimes[2]; // Store the last 2 hall sensor activation times

// PHYSICAL CONSTANTS
float   VT_FREQ = 10000000;
float   VT_T = 0.0000001;
float   TARGET_STEER = 0.7;  
float   VIDEO_LINE_TIME   = 0.000064;
float   SERVO_CENTER = 145.0;
float   SERVO_LEFT = 100.0;
float   SERVO_RIGHT = 190.0;


// SPEED PID METRICS & CONSTANTS
float   MotorPWMOut;

// STEER PID METRICS & CONSTANTS
float   currentSteer = 0.7;		// Dummy value for initial steer
float   Kpd = 75.0;
float   Kid = 0.45;
float   Kdd = 37.5;
float   dSteerLastError;
float   iSteerError;
float   SteerPWMOut;            // Duty cycle for servo to drive car straight
float   priorPWM;


// RUN METRICS
int     lineISRTrig = 0;
int     blackSamples = 0;
float   blackAvg = 0;
float   lineStart = 65535;
float   slowFlag = 0;


/* VIDEO CAMERA ISR
 * Calculate the current line position based on 
 */

CY_ISR(line_isr) {
    lineISRTrig++;
    if (lineISRTrig == 10 || lineISRTrig == 55) {
        // Get rising and falling edges for this line and black tape

        blackAvg += VideoTimer_ReadCapture() / 2.0; // Falling edge
        blackSamples++;
    }
    if (blackSamples == 2) {
        float blackTime  = (float)(lineStart - blackAvg) * VT_T;
        currentSteer = blackTime / VIDEO_LINE_TIME;
    }
    
    VideoTimer_ReadStatusRegister();
}

/* PD CONTROL FUNCTION: STEERING
 */

uint8 updateSteering() {
    float pControl = 0.0;
    float iControl = 0.0;
    float dControl = 0.0;
    float newPWM   = 0.0;
    
    // Error
    float error = currentSteer - TARGET_STEER;
    
    // Proportional control:
    pControl = Kpd * error;
    
    // Integral err accumulator
    iSteerError += error;
    iControl = Kid * iSteerError;
    
    // Derivative err calculation
    dControl = Kdd * (dSteerLastError - error);
    dSteerLastError = error;

    // PID to drive PWM
    newPWM = SteerPWMOut - (pControl + iControl + dControl);
    if (newPWM <= SERVO_LEFT) { newPWM = SERVO_LEFT + 1; }
    else if (newPWM >= SERVO_RIGHT) { newPWM = SERVO_RIGHT - 1; }

    priorPWM = newPWM;
    
    char str[16];
    sprintf(str, "%f\t%f\t%f\n\r", pControl, dControl, newPWM);
    UART_PutString(str);
    
    return newPWM;
}

CY_ISR(steer_isr) {
    // Drive PWM normally using PID control algorithm
    uint8 nPWM = updateSteering();
    
    lineISRTrig = 0;
    blackAvg = 0;
    blackSamples = 0;
    
    // Adjust speed
    float steerDiff = 145 - nPWM;
    if (steerDiff < 0) { steerDiff = steerDiff * -1; }
    float adjust = 28 * (steerDiff / 45);
    MotorPWM_WriteCompare(MotorPWMOut - adjust);
    SteerPWM_WriteCompare(nPWM);
}

int main(void)
{
    /* Enable global interrupts. */
    CyGlobalIntEnable; 

    /* Initialization code */
    LCD_Start();
	UART_Start();
    
    MotorPWM_Start();
    MotorPWMOut = 48;
    priorPWM = MotorPWMOut;
    MotorPWM_WriteCompare(MotorPWMOut);
    
    // Navigation Control
    SteerPWM_Start();
    CVOComparator_Start();
    VCompare_Start();
    VTClock_Start();
    VideoTimer_Start();
    LineInterrupt_Start();
    LineInterrupt_SetVector(line_isr);
    SteerInterrupt_Start();
    SteerInterrupt_SetVector(steer_isr);
    
    // Initialize Navigation PID variables
    iSteerError = 0.0;
    dSteerLastError = 0.0;
    SteerPWMOut = SERVO_CENTER;
    SteerPWM_WriteCompare(SteerPWMOut);

    
    for(;;) { }
}

