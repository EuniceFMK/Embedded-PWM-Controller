/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************

-------------------------- END-OF-HEADER -----------------------------
* File    : main.c
* Purpose : PWM consolidation lab for STM32G031 microcontroller
*           Allows control of PWM duty cycle and frequency via UART
*           and physical switches.
* Author  : Eunice De Grace Fmukam Ngadjou
*/

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "gpio.h"
#include "stm32g031xx.h"
#include "utils.h"
#include "uart.h"
#include "clock.h"
#include "timer.h"
/*********************************************************************
 *
 *       main()
 *
 *  Function description
 *   Application entry point.
 */
typedef struct
{
  int pin_number;        // Pin number on the port
  GPIO_TypeDef *pin_port;       // GPIO port (GPIOA, GPIOB, GPIOC)
} PIN_ASSIGNMENT;

// Switch definitions
const PIN_ASSIGNMENT SWITCH_A = {0, GPIOB};
const PIN_ASSIGNMENT SWITCH_B = {5, GPIOB};
const PIN_ASSIGNMENT SWITCH_C = {2, GPIOB};
const PIN_ASSIGNMENT SWITCH_D = {4, GPIOB};

/**
 * @brief  Configure a GPIO pin as input or output
 * @param  pPort: GPIO port (GPIOA, GPIOB, etc.)
 * @param  pin_number: Pin number
 * @param  pMode: 'I' = Input, 'O' = Output
 * @param  pClock: 'Y' = enable clock, 'N' = do not enable
 */
void _GPIO_SetPinMode(GPIO_TypeDef *pPort, int pin_number, char pMode, char pClock)
{
  if (pClock == 'Y')
  {
    if (pPort == GPIOA)
    {
      RCC->IOPENR |= RCC_IOPENR_GPIOAEN; // Enable GPIO A
    }
    else if (pPort == GPIOB)
    {
      RCC->IOPENR |= RCC_IOPENR_GPIOBEN; // Enable GPIO B
    }
    else if (pPort == GPIOC)
    {
      RCC->IOPENR |= RCC_IOPENR_GPIOCEN; // Enable GPIO A
    }
  }

  if (pMode == 'I')
  {
    GPIO_InitInput(pPort, pin_number);
  }

  if (pMode == 'O')
  {
    GPIO_InitOutput(pPort, pin_number);
  }
}
uint32_t lastFreq = 0;
uint32_t lastDuty = 0;

/**
 * @brief  Calculate PWM frequency in Hz
 * @param  TIMx: Timer peripheral
 * @return PWM frequency
 */
uint32_t Get_PWM_Frequency(TIM_TypeDef *TIMx)
{
  uint32_t timer_clk = SystemCoreClock; // 32 MHz
  uint32_t prescaler = TIMx->PSC + 1;
  uint32_t arr = TIMx->ARR + 1;

  return timer_clk / (prescaler * arr);
}

/**
 * @brief  Calculate duty cycle in percent for a given channel
 * @param  TIMx: Timer peripheral
 * @param  channel: Timer channel (1,2, etc.)
 * @return Duty cycle in %
 */
uint32_t Get_Duty_Percent(TIM_TypeDef *TIMx, uint8_t channel)
{
  uint32_t arr = TIMx->ARR + 1;
  uint32_t ccr = TIMx->CCR1; 

  return (ccr * 100) / arr;
}


int main(void)
 {

   // -----------------------------
  // Enable clocks for peripherals
 // -----------------------------
  RCC->APBENR1 |= RCC_APBENR1_PWREN;
  RCC->IOPENR |= RCC_IOPENR_GPIOBEN;   // Enable GPIO B
  RCC->IOPENR |= RCC_IOPENR_GPIOAEN;   // Enable GPIO A
  RCC->IOPENR |= RCC_IOPENR_GPIOCEN;   // Enable GPIO C
  RCC->APBENR2 |= RCC_APBENR2_TIM14EN; // Enable timer 14F

  unsigned char rxData = 0; // Variable for the receoved data in the usart
  uint8_t en = 0;           // Variable to hold the enable state
  uint16_t duty = 50;

  int prevA = 1, prevB = 1, prevC = 1, prevD = 1;
  uint8_t index = 0;
  uint32_t period[5] = {10000, 2000, 1000, 200, 100};

  /*Define HCLK clock ratio to the FLASH,
 slow down system to access flash (RM 3.7.1)*/
  FLASH->ACR |= FLASH_ACR_PRFTEN_Msk;  // Enable instruction prefetch
  FLASH->ACR |= FLASH_ACR_LATENCY_Msk; // One wait state is used to read a word in the NVM.

  /*Set the alternate function for debug purpose*/
  GPIO_InitAlternateF(GPIOA, 7, 4);        // Set PA7 as AF4
  GPIO_SetSpeed(GPIOA, 7, Speed_VeryHigh); // Set the speed to high speed mode

  /*Init the SysClck*/
  Clock_InitPll(PLL_32MHZ);
  Clock_EnableOutput(MCO_Sel_SYSCLK, MCO_Div1);

  /*Init the UART*/
  UART_Init(USART2, 19200, 1);

  /*Timer init*/
  Timer_Init(TIM14, 32, 1000);

  /*Configure the PWM1 channelmode*/
  Timer_SetupChannel(TIM14, TimCCR1, Pwm1);
  Timer_SetEnable(TIM14, 1);
  Timer_WriteCCR(TIM14, TimCCR1, duty);

  // Configure the GPIO  
  _GPIO_SetPinMode(SWITCH_A.pin_port, SWITCH_A.pin_number, 'I', 'Y');
  _GPIO_SetPinMode(SWITCH_B.pin_port, SWITCH_B.pin_number, 'I', 'Y');
  _GPIO_SetPinMode(SWITCH_C.pin_port, SWITCH_C.pin_number, 'I', 'Y');
  _GPIO_SetPinMode(SWITCH_D.pin_port, SWITCH_D.pin_number, 'I', 'Y');
  GPIO_SetPullMode(SWITCH_A.pin_port, SWITCH_A.pin_number, PullMode_PullUp);
  GPIO_SetPullMode(SWITCH_B.pin_port, SWITCH_B.pin_number, PullMode_PullUp);
  GPIO_SetPullMode(SWITCH_C.pin_port, SWITCH_C.pin_number, PullMode_PullUp);
  GPIO_SetPullMode(SWITCH_D.pin_port, SWITCH_D.pin_number, PullMode_PullUp);

  /*Display the instructions in the terminal*/
  TERM_ClearScreen(USART2);
  TERM_GoToXY(USART2, 1, 2);
  UART_TxStr(USART2, "  Eunice De Grace Fmukam Ngadjou - LAB2 - PWM Consolidation \r\n\n");
  TERM_GoToXY(USART2, 1, 4);
  UART_TxStr(USART2, " Follow the instructions:  \r\n\n");
  TERM_GoToXY(USART2, 1, 6);
  UART_TxStr(USART2, " Press the bar space to toggle the PWM   \r\n\n");
  TERM_GoToXY(USART2, 1, 8);
  UART_TxStr(USART2, " Press + to increase the duty by 5 \r\n\n");
  TERM_GoToXY(USART2, 1, 10);
  UART_TxStr(USART2, " Press - to decrease the duty by 5  \r\n\n");
  TERM_GoToXY(USART2, 1, 12);
  UART_TxStr(USART2, " Press a numeric key to modify the duty  \r\n\n");
  TERM_GoToXY(USART2, 1, 14);
  UART_TxStr(USART2, " Press s1 to decrease the duty by 1  \r\n\n");
  TERM_GoToXY(USART2, 1, 16);
  UART_TxStr(USART2, " Press s2 to increase the duty by 1  \r\n\n");
  TERM_GoToXY(USART2, 1, 18);
  UART_TxStr(USART2, " Press s3 to go to the previous frequency  \r\n\n");
  TERM_GoToXY(USART2, 1, 21);
  UART_TxStr(USART2, " Press s4 to go to the next frequency   \r\n\n");

  while (1)
  {
    SystemCoreClockUpdate();
    
    //Variables for the Switch States
    int swA = GPIO_Read(SWITCH_A.pin_port, SWITCH_A.pin_number);
    int swB = GPIO_Read(SWITCH_B.pin_port, SWITCH_B.pin_number);
    int swC = GPIO_Read(SWITCH_C.pin_port, SWITCH_C.pin_number);
    int swD = GPIO_Read(SWITCH_D.pin_port, SWITCH_D.pin_number);

    printf("SYSCLK = %lu Hz\n", SystemCoreClock);      //Disply the clock frequency in the console

    // Handle space, +, -, numeric keys, frequency selection A-E
    if (UART_RxByte(USART2, &rxData))
    {
      /*The space Character received*/
      if (rxData == 32)
      {
        en = !en;
        Timer_SetEnable(TIM14, en);       //enable the timer
      }

      /*The + character received*/
      if (rxData == 43)
      {
        if (duty <= 950)
          duty += 50;
        Timer_WriteCCR(TIM14, TimCCR1, duty); // Decrease the positive duty cycle by 5%
      }

      /*The - character pressed*/
      if (rxData == 45)
      {
        if (duty >= 50)
          duty -= 50;
        Timer_WriteCCR(TIM14, TimCCR1, duty); // Increase the positive duty cycle by 5%
      }

      // Numeric key received
      if (rxData >= '0' && rxData <= '9')
      {
        duty = 100 * (rxData - '0'); // Convert ASCII '0'-'9' to 0-90
        Timer_WriteCCR(TIM14, TimCCR1, duty);
      }

      // A character received
      if (rxData == 'A')
      {
        index = 0;
        TIM14->ARR = period[index] - 1; // period
        TIM14 -> CCR1 = ((TIM14->ARR+1)*duty/10)/100;
      }

      //B character received
      if (rxData == 'B')
      {
        index = 1;
        TIM14->ARR = period[index] - 1; // period
        TIM14 -> CCR1 = ((TIM14->ARR+1)*duty/10)/100;
      }

      //C character received
      if (rxData == 'C')
      {
        index = 2;
        TIM14->ARR = period[index] - 1; // period
        TIM14 -> CCR1 = ((TIM14->ARR+1)*duty/10)/100;
      }

      // D character received
      if (rxData == 'D')
      {
        index = 3;
        TIM14->ARR = period[index] - 1; // 5 kHz
       TIM14 -> CCR1 = ((TIM14->ARR+1)*duty/10)/100;
      }

      // E character received
      if (rxData == 'E')
      {
        index = 4;
        TIM14->ARR = period[index] - 1; // 10 kHz
        TIM14 -> CCR1 = ((TIM14->ARR+1)*duty/10)/100;
      }
    }

    // Handle switch presses for duty and frequency adjustment 
    if (swA != prevA)
    {
      if (duty >= 10)
        duty -= 10;
      Timer_WriteCCR(TIM14, TimCCR1, duty); // Increase the positive duty cycle by 5%
      prevA = swA;
    }

    if (swB != prevB)
    {
      if (duty <= 1000)
        duty += 10;
      Timer_WriteCCR(TIM14, TimCCR1, duty); // Increase the positive duty cycle by 5%
      prevB = swB;
    }

    if (swC != prevC)
    {
      TIM14->ARR = period[index - 1] - 1;    // Go to the previous period
      prevC = swC;
    }

    if (swD != prevD)
    {
      TIM14->ARR = period[index + 1] - 1;     //Go to the next period
      prevD = swD;
    }

    uint32_t freq = Get_PWM_Frequency(TIM14);
    uint32_t dutyPercent = Get_Duty_Percent(TIM14, 1);

    if (freq != lastFreq || dutyPercent != lastDuty)
    {
      char buffer[64];

      sprintf(buffer, "Freq = %lu Hz | Duty = %lu %%\r\n", freq, dutyPercent);
      UART_TxStr(USART2, buffer);

      lastFreq = freq;
      lastDuty = dutyPercent;
    }
  }
}


/*************************** End of file ****************************/
