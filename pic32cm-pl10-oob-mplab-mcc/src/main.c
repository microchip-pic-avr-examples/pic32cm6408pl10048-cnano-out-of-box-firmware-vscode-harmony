/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************
#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "config/default/touch/touch.h"

// *****************************************************************************
// *****************************************************************************
// Section: User Defined MACROS
// *****************************************************************************
// *****************************************************************************
#define USART_DISPLAY_DELAY        (5000)
#define DEFAULT_TOGGLESPEED        (1000)
#define SWITCHPRESS_TOGGLESPEED    (500)
#define TOUCH_TOGGLESPEED          (100)
#define DV_START_VALUE             (0x03)
#define DV_STOP_VALUE              (0xFC)
#define RAMP_DELAY_MS              (10)
#define SWITCH_PRESSED             (0)
#define SWITCH_RELEASED            (1)
#define DATA_SIZE                  (1U)

// *****************************************************************************
// *****************************************************************************
// Section: User Defined variables & functions declaration
// *****************************************************************************
// *****************************************************************************
volatile uint32_t toggleIntervalMs = DEFAULT_TOGGLESPEED;       // Default interval
volatile bool monitorSwitch        = false;     
volatile bool intervalToggled      = false;     // Flag to ensure the toggle happens only once per press

volatile bool touchDetected = false;
extern volatile uint8_t measurement_done_touch;

typedef enum {
    BUTTON_IDLE,
    BUTTON_DEBOUNCING,
    BUTTON_PRESSED
} button_state_t;

typedef enum {
    SPEED_DEFAULT,
    SPEED_SWITCH,
    SPEED_TOUCH
} speed_source_t;

volatile speed_source_t currentSpeedSource = SPEED_DEFAULT;
volatile bool switchToggleState = false;                    // false: default, true: switched
volatile bool touchToggleState = false;                     // false: default, true: touched
volatile bool rampMode = false;                             // false: default, true: ramp single on switch press   
volatile static uint8_t counter = 0;
static bool prevTouchDetected = false;

volatile button_state_t buttonState = BUTTON_IDLE;
volatile bool debounceInProgress = false;

static void TouchStatus(void);
static void DefaultDisplayMessage(void);
static void TC0_UserInterruptHandler(TC_TIMER_STATUS status, uintptr_t context);
static void Send_DataVisualizer_Data(uint8_t txData);
static void Send_DataVisualizer_Ramp(void);

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main(void)
{
    SYS_Initialize(NULL);

    TC0_TimerCallbackRegister(TC0_UserInterruptHandler, 0);
    TC0_TimerStop();

    SYSTICK_TimerStart();
    
    SYSTICK_DelayMs(USART_DISPLAY_DELAY);

    DefaultDisplayMessage();

    uint32_t lastToggleTime = SYSTICK_GetTickCounter();

    while (true)
    {
        SYS_Tasks();

        uint32_t currentTime = SYSTICK_GetTickCounter();
        if ((currentTime - lastToggleTime) >= toggleIntervalMs)
        {
            LED_Toggle();
            lastToggleTime = currentTime;
        }

        // User Input Monitoring
        if (SERCOM1_USART_ReceiverIsReady())
        {
            char userInput = SERCOM1_USART_ReadByte();

            switch (userInput)
            {
                case '0':
                    rampMode = false;
                    monitorSwitch = false;
                    toggleIntervalMs = DEFAULT_TOGGLESPEED; // Reset to default toggling speed
                    buttonState = BUTTON_IDLE;
                    debounceInProgress = false;
                    intervalToggled = false;
                    touchDetected = false;
                    currentSpeedSource = SPEED_DEFAULT;
                    switchToggleState = false;
                    touchToggleState = false;
                    TC0_TimerStop();
                    printf("\n\n\n");
                    DefaultDisplayMessage();
                    break;
                case '1':
                    rampMode = false;
                    monitorSwitch = false;
                    toggleIntervalMs = DEFAULT_TOGGLESPEED; // Reset to default toggling speed
                    buttonState = BUTTON_IDLE;
                    debounceInProgress = false;
                    intervalToggled = false;
                    touchDetected = false;
                    currentSpeedSource = SPEED_DEFAULT;
                    switchToggleState = false;
                    touchToggleState = false;
                    TC0_TimerStop();
                    printf("\n\n\n");
                    printf("\n\r Program - 1 is Selected. Program - 1 is LED Blinking at 1sec...!!\n\n\n\r");
                    break;
                case '2':
                    rampMode = false;
                    monitorSwitch = true;                    
                    printf("\n\r Program - 2 is Selected. Program - 2 is LED Blinking speed variation...!!\n\r");
                    printf("\n\r Monitoring mechanical switch & touch button. Press the switch/touch button to toggle blink rate...\n\n\n\r");
                    break;
                case '3':
                    rampMode = true;
                    monitorSwitch = false;
                    toggleIntervalMs = DEFAULT_TOGGLESPEED; // Reset to default toggling speed
                    buttonState = BUTTON_IDLE;
                    debounceInProgress = false;
                    intervalToggled = false;
                    touchDetected = false;
                    currentSpeedSource = SPEED_DEFAULT;
                    switchToggleState = false;
                    touchToggleState = false;
                    TC0_TimerStop();
                    printf("\n\r Program - 3 is Selected. Ramp graph will be displayed when mechanical switch is pressed.\n\n\n\r");
                    break;
                default:
                    rampMode = false;
                    monitorSwitch = false;
                    toggleIntervalMs = DEFAULT_TOGGLESPEED; // Reset to default toggling speed
                    buttonState = BUTTON_IDLE;
                    debounceInProgress = false;
                    intervalToggled = false;
                    touchDetected = false;
                    currentSpeedSource = SPEED_DEFAULT;
                    switchToggleState = false;
                    touchToggleState = false;
                    TC0_TimerStop();
                    printf("\n\r INVALID INPUT...!!\n\n\n\r");
                    break;
            }
        }
        
        if (rampMode)
        {
            // Send ramp data while mechanical switch is pressed
            if (SW_Get() == SWITCH_PRESSED)
            {
                Send_DataVisualizer_Ramp();
            }
            else
            {
                counter = 0;
            }
        }

        // Switch/Touch Button Monitoring (only if enabled)
        if (monitorSwitch)
        {
            touch_process();
            if (measurement_done_touch == 1u)
            {
                // process touch data if needed
                measurement_done_touch = 0u;                
            }
            TouchStatus();

            if (touchDetected && !prevTouchDetected)
            {
                touchToggleState = !touchToggleState;
                if (touchToggleState)
                {
                    currentSpeedSource = SPEED_TOUCH;
                    toggleIntervalMs = TOUCH_TOGGLESPEED;
                } 
                else 
                {
                    currentSpeedSource = SPEED_DEFAULT;
                    toggleIntervalMs = DEFAULT_TOGGLESPEED;
                }
            }
            prevTouchDetected = touchDetected;

            if (!touchDetected)
            {
                switch (buttonState)
                {
                    case BUTTON_IDLE:
                        if (SW_Get() == SWITCH_PRESSED && !debounceInProgress)
                        {
                            debounceInProgress = true;
                            buttonState = BUTTON_DEBOUNCING;
                            TC0_TimerStart(); // Start debounce timer
                        }
                        break;

                    case BUTTON_PRESSED:
                        // Wait for release
                        if (SW_Get() == SWITCH_RELEASED)
                        {
                            buttonState = BUTTON_IDLE;
                        }
                        break;

                    case BUTTON_DEBOUNCING:
                        // Wait for timer interrupt to set BUTTON_PRESSED
                        break;
                }
            }
        }
    }
    return (EXIT_FAILURE);
}

// *****************************************************************************
// *****************************************************************************
// Section: User Defined Function Definitions
// *****************************************************************************
// *****************************************************************************

/*============================================================================
static void DefaultDisplayMessage(void)
------------------------------------------------------------------------------
Purpose:   Displays the default menu and welcome message on the terminal.
Input  :   none
Output :   none
Notes  :   Called at startup and when menu is requested.
============================================================================*/

static void DefaultDisplayMessage(void)
{
    printf("\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*                     Out of the box application for PIC32CM-PL10 Curiosity Nano                        *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*        MMMMMMMMMNddhysyyyysyyhdmMMNNNMMMMM                                                            *\r\n");
    printf("*        MMMMMMmhssssssssssssssssshMNmmMMMMM                                                            *\r\n");
    printf("*        MMMMdyssssssssssssssssssssyNMMMMMMM                                                            *\r\n");
    printf("*        MMmyssssso-`.ossssssso-.-osymMMMMMM                                                            *\r\n");
    printf("*        Mdssssss/`   `/sssss:    `+ssdMMMMM       __  __ _                     _     _                 *\r\n");
    printf("*        mssssss/       -sss-       /ssyNMMM      |  \\/  (_)                   | |   (_)                *\r\n");
    printf("*        yssssoso-       .oso.       -ssymMM      | \\  / |_  ___ _ __ ___   ___| |__  _ _ __            *\r\n");
    printf("*        ysso- -ss/`      `/ss-       .ossdM      | |\\/| | |/ __| '__/ _ \\ / __| '_ \\| | '_ \\           *\r\n");
    printf("*        ys+`   .os+`       :ss/`      `/ssh      | |  | | | (__| | | (_) | (__| | | | | |_) |          *\r\n");
    printf("*        y:      `+so-       .os+`       :sh      |_|  |_|_|\\___|_|  \\___/ \\___|_| |_|_| .__/           *\r\n");
    printf("*        m`      -osss/       -sso-       /M                                           | |              *\r\n");
    printf("*        Mh`   `/ssssss+`    :sssss/     -NM                                           |_|              *\r\n");
    printf("*        MMm: -osssssssso-`.+sssssss+`  +NMM                                                            *\r\n");
    printf("*        MMMMhysssssssssssssssssssssso+mMMMM                                                            *\r\n");
    printf("*        MMMMMMNdysssssssssssssssssydNMMMMMM                                                            *\r\n");
    printf("*        MMMMMMMMMNmdhyyysssyyhhdmMMMMMMMMMM                                                            *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*                                                                                                       *\r\n");
    printf("* -Press a key corresponding to a program:                                                              *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("* '1' - Default program; LED blinking                                                                   *\r\n");
    printf("* '2' - Press mechanical switch or touch button to vary the LED blinking speed.                         *\r\n");
    printf("* '3' - Ramp graph displayed on data streamer for the duration of touch on the switch.                  *\r\n");
    printf("* '0' - To view the menu again and reset everything                                                     *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("* - Any other input is considered as Invalid Input.                                                     *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*********************************************************************************************************\r\n");
}

/*============================================================================
static void TC0_UserInterruptHandler(TC_TIMER_STATUS status, uintptr_t context)
------------------------------------------------------------------------------
Purpose:   Interrupt handler for TC0 timer. Handles debounce and toggling logic
           for the mechanical switch and updates LED blink interval accordingly.
Input  :   status  - Timer status flags
           context - User context (unused)
Output :   none
Notes  :   Registered as callback for TC0 timer interrupt.
============================================================================*/

static void TC0_UserInterruptHandler(TC_TIMER_STATUS status, uintptr_t context)
{
    TC0_TimerStop();

    if (SW_Get() == SWITCH_PRESSED && buttonState == BUTTON_DEBOUNCING)
    {
        buttonState = BUTTON_PRESSED;

        // If touch is active, switch takes priority and sets to 500ms
        if (currentSpeedSource == SPEED_TOUCH) 
        {
            currentSpeedSource = SPEED_SWITCH;
            toggleIntervalMs = SWITCHPRESS_TOGGLESPEED;
            switchToggleState = true;
            touchToggleState = false;
        }
        else if (!switchToggleState) 
        {
            currentSpeedSource = SPEED_SWITCH;
            toggleIntervalMs = SWITCHPRESS_TOGGLESPEED;
            switchToggleState = true;
        }
        else 
        {
            currentSpeedSource = SPEED_DEFAULT;
            toggleIntervalMs = DEFAULT_TOGGLESPEED;
            switchToggleState = false;
        }
    }
    debounceInProgress = false;
}

/*============================================================================
static void touch_status_display(void)
------------------------------------------------------------------------------
Purpose: Sample code snippet to demonstrate how to check the status of the 
         sensors
Input  : none
Output : none
Notes  : none
============================================================================*/

static void TouchStatus(void)
{
    uint8_t key_status = 0u;
    key_status = get_sensor_state(0) & KEY_TOUCHED_MASK;
    if (0u != key_status) 
    {
        //Touch detected
        touchDetected = true;        
    } 
    else 
    {
        //No Touch detected
        touchDetected = false;        
    }
}

/*============================================================================
static void Send_DataVisualizer_Data(uint8_t txData)
------------------------------------------------------------------------------
Purpose:   Sends a single byte of data to the Data Visualizer via USART.
Input  :   txData - Data byte to send
Output :   none
Notes  :   Waits for USART transmitter to be ready before sending.
============================================================================*/

static void Send_DataVisualizer_Data(uint8_t txData)
{
    while(!SERCOM1_USART_TransmitterIsReady());
    SERCOM1_USART_Write(&txData, DATA_SIZE);
}

/*============================================================================
static void Send_DataVisualizer_Ramp(void)
------------------------------------------------------------------------------
Purpose:   Sends a ramp sequence (start, incrementing value, stop) to the
           Data Visualizer at fixed intervals while the mechanical switch is pressed.
Input  :   none
Output :   none
Notes  :   Uses SYSTICK for non-blocking timing.
============================================================================*/

static void Send_DataVisualizer_Ramp(void)
{    
    static uint32_t lastRampTime = 0;
    uint32_t currentTime = SYSTICK_GetTickCounter();

    if ((currentTime - lastRampTime) >= RAMP_DELAY_MS)
    {
        Send_DataVisualizer_Data(DV_START_VALUE);
        Send_DataVisualizer_Data(counter++);
        Send_DataVisualizer_Data(DV_STOP_VALUE);
        lastRampTime = currentTime;
    }
}

/*******************************************************************************
 End of File
*/

