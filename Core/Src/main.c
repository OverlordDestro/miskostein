/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc.h"
#include "crc.h"
#include "dac.h"
#include "dma.h"
#include "fdcan.h"
#include "i2c.h"
#include "quadspi.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"
#include "fmc.h"

#include "usbd_cdc_if.h"
#include "lcd.h"
#include "lcd_demo.h"
#include "ugui.h"
#include "lcd_ugui.h"
#include "XPT2046_touch.h"
#include "joystick.h"

#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
/* USER CODE END Includes */


/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
//map info, can be increased or decreased depending on what you want
//but extremely annoying to draw the map without a program
#define screenWidth 360
#define screenHeight 240
#define texWidth 64
#define texHeight 64
#define mapWidth 24
#define mapHeight 24

int w = screenWidth;
int h = screenHeight;
int worldMap[mapWidth][mapHeight]=
{
  {4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,7,7,7,7,7,7,7,7},
  {4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,0,0,0,0,0,0,7},
  {4,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7},
  {4,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7},
  {4,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,7,0,0,0,0,0,0,7},
  {4,0,4,0,0,0,0,5,5,5,5,5,5,5,5,5,7,7,0,7,7,7,7,7},
  {4,0,5,0,0,0,0,5,0,5,0,5,0,5,0,5,7,0,0,0,7,7,7,1},
  {4,0,6,0,0,0,0,5,0,0,0,0,0,0,0,5,7,0,0,0,0,0,0,8},
  {4,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,7,7,1},
  {4,0,8,0,0,0,0,5,0,0,0,0,0,0,0,5,7,0,0,0,0,0,0,8},
  {4,0,0,0,0,0,0,5,0,0,0,0,0,0,0,5,7,0,0,0,7,7,7,1},
  {4,0,0,0,0,0,0,5,5,5,5,0,5,5,5,5,7,7,7,7,7,7,7,1},
  {6,6,6,6,6,6,6,6,6,6,6,0,6,6,6,6,6,6,6,6,6,6,6,6},
  {8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4},
  {6,6,6,6,6,6,0,6,6,6,6,0,6,6,6,6,6,6,6,6,6,6,6,6},
  {4,4,4,4,4,4,0,4,4,4,6,0,6,2,2,2,2,2,2,2,3,3,3,3},
  {4,0,0,0,0,0,0,0,0,4,6,0,6,2,0,0,0,0,0,2,0,0,0,2},
  {4,0,0,0,0,0,0,0,0,0,0,0,6,2,0,0,5,0,0,2,0,0,0,2},
  {4,0,0,0,0,0,0,0,0,4,6,0,6,2,0,0,0,0,0,2,2,0,2,2},
  {4,0,6,0,6,0,0,0,0,4,6,0,0,0,0,0,5,0,0,0,0,0,0,2},
  {4,0,0,5,0,0,0,0,0,4,6,0,6,2,0,0,0,0,0,2,2,0,2,2},
  {4,0,6,0,6,0,0,0,0,4,6,0,6,2,0,0,5,0,0,2,0,0,0,2},
  {4,0,0,0,0,0,0,0,0,4,6,0,6,2,0,0,0,0,0,2,0,0,0,2},
  {4,4,4,4,4,4,4,4,4,4,1,1,1,2,2,2,2,2,2,3,3,3,3,3}
};
float newTime = 0; //time of new frame
float oldTime = 0; //time of old frame
float posX = 22, posY = 11.5;  //position of player
float dirX = -1, dirY = 0; //direction vector
float planeX = 0, planeY = 0.66; //2D raycast of world
float dirZ = 0;
uint32_t buffer[screenHeight][screenWidth]; // unused buffer definition

int main(void)
{
  /* USER CODE BEGIN 1 */
	//joystick and others setup
	coord_t joystick_raw={0,0}, joystick_new={0,0}, joystick_prev={0,0};
	joystick_t joystick;

	char MSG[100]={0};
	uint16_t touch_x = 0, touch_y = 0;

	char str[50];
	float bitrate;


	uint32_t **textures = (uint32_t **)malloc(8 * sizeof(uint32_t *));
//	**textures = texture_generator(**textures);
	//screen(screenWidth, screenHeight, 0, "Raycaster");
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_FMC_Init();
  MX_I2C2_Init();
  MX_UART4_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_QUADSPI1_Init();
  MX_SPI1_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_TIM20_Init();
  MX_ADC3_Init();
  MX_DAC1_Init();
  MX_DAC2_Init();
  MX_FDCAN2_Init();
  MX_I2C1_Init();
  MX_TIM15_Init();
  MX_USART3_UART_Init();
  MX_USB_Device_Init();
  MX_DMA_Init();
  MX_CRC_Init();
  /* USER CODE BEGIN 2 */

  MX_ADC4_Init();	//bug workaround: https://community.st.com/s/question/0D50X0000BVnBhASQV/bug-report-dma-and-adc-initialization-order-changed-in-stm32f4-hal-v1241-causing-incorrect-adc-operation

  LCD_Init();
  LCD_UG_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  //making the first frame all black and joystick setup
  UG_FillFrame(00, 0, 360, 240, C_BLACK);
  joystick_init(&joystick);
  HAL_ADC_Start_DMA(&hadc4, &joystick_raw, 2);
  while (1)
  {
	  //original back buffer but outdated and flickery
	  //for(int i = 0; i < 8; i++) texture[i].resize(texWidth * texHeight);
	  //UG_FillFrame(00, 0, 360, 240, C_BLACK);

	  for(int x = 0; x < (int)w; x++)
	      {
		  	//camera
		  	float cameraX = 2 * x / (float)w - 1;
		    float rayDirX = dirX + planeX * cameraX;
		    float rayDirY = dirY + planeY * cameraX;

	        //locating the player
	        int mapX = (int)posX;
	        int mapY = (int)posY;

	        //distance of rays from current position
	        float sideDistX;
	        float sideDistY;

	         //distances of rays from one side to the other
	        float deltaDistX = (rayDirX == 0) ? 1e30 : fabs(1 / rayDirX);
	        float deltaDistY = (rayDirY == 0) ? 1e30 : fabs(1 / rayDirY);
	        float perpWallDist;

	        int stepX;//which direction to move in
	        int stepY;

	        int hit = 0; //did raycast hit a wall
	        int side; //which side of the wall did I hit

	        //calculate step and initial sideDist
	        if (rayDirX < 0)
	        {
	          stepX = -1;
	          sideDistX = (posX - mapX) * deltaDistX;
	        }
	        else
	        {
	          stepX = 1;
	          sideDistX = (mapX + 1.0 - posX) * deltaDistX;
	        }
	        if (rayDirY < 0)
	        {
	          stepY = -1;
	          sideDistY = (posY - mapY) * deltaDistY;
	        }
	        else
	        {
	          stepY = 1;
	          sideDistY = (mapY + 1.0 - posY) * deltaDistY;
	        }

	        //check collisions
	        while (hit == 0)
	        {
	          //checking
	          if (sideDistX < sideDistY)
	          {
	            sideDistX += deltaDistX;
	            mapX += stepX;
	            side = 0;
	          }
	          else
	          {
	            sideDistY += deltaDistY;
	            mapY += stepY;
	            side = 1;
	          }
	          //is a wall block hit
	          if (worldMap[mapX][mapY] > 0) hit = 1;

	        }
	        //simple fix to raycasts results to prevent fisheye
	        if(side == 0) perpWallDist = (sideDistX - deltaDistX);
	        else          perpWallDist = (sideDistY - deltaDistY);
	        //calculations to measure how long the wall line should be
	        int lineHeight = (int)(h / (perpWallDist));

	        //setting the start and end point of a line in a wall + the rotation of the camera to declare points where to draw a line
	        int drawStart = -lineHeight / 2 + h / 2 - dirZ;
	        if(drawStart < 0)drawStart = 0;
	        int drawEnd = lineHeight / 2 + h / 2 - dirZ;
	        if(drawEnd >= h)drawEnd = h - 1;

	        //setting wall colors
	        UG_COLOR color;
	        switch(worldMap[mapX][mapY])
	        {
	          case 1: color = C_PURPLE;  break;
	          case 2: color = C_WHITE;  break;
	          case 3: color = C_YELLOW;   break;
	          case 4: color = C_WHITE;  break;
	          case 5: color = C_CYAN; break;
	          case 6: color = C_RED; break;
	          case 7: color = C_LIME; break;
	          default: color = C_ORANGE; break;
	        }

	        //setting the brightness of walls to add a bit of depth of field
	        if (side == 1) {color = color / 2;}

	        //drawing the walls and the background
	        //verLine(x, drawStart, drawEnd, color);
	        //UG_DrawLine(x,0,x,240, C_BLACK);//bandage backbuffer cleaner, doubles the drawing operations and is very noticeable, but wont give seizure
	        UG_DrawLine(x,drawStart,x,drawEnd,color);
	        UG_DrawLine(x,drawEnd,x,240,C_BLACK);
	        UG_DrawLine(x,drawStart,x,0,C_BLACK);

	        joystick_get(&joystick_raw, &joystick_new, &joystick);

	            //joystick stuff to move the camera up and down
	        	//interesting side effect of doing this is some glitches when increasing the +=1 to something higher like += 10,
	        	//but can also slowly pan up and down if you dont move the joystick to the max instantly
	        	/*if(joystick_prev.y < joystick_new.y)
	        		dirZ += 1;
	        	if(joystick_prev.y > joystick_new.y)
	        		dirZ -= 1;
	        joystick_prev.x = joystick_new.x;
	        joystick_prev.y = joystick_new.y;*/
	      }
	  	//UG_FillScreen(C_PURPLE); //meant to clear back-buffer but is too visible and flashy
	  	//spent a lot of time trying to figure out a way to make a backbuffer myself but it was too annoying to get working

	  player();
  }
  //HAL_Delay(13);
  /* USER CODE END 3 */
}

//the player code is in it's own function in the while, but the camera movement for panning up and down is in its own
//since was too lazy to rewrite how the code works just for the joy-stick
int player(void){
	//custom frame time system to correctly move the player
    oldTime = newTime;
    newTime = HAL_GetTick();
    float frameTime = (newTime - oldTime) / 1000.0;

    //speed modifiers
    float moveSpeed = frameTime * 5.0; //movement speed of the player
    float rotSpeed = frameTime * 3.0; //rotation speed of the player
    int ButtonStateCurrentUP = HAL_GPIO_ReadPin(BTN_UP_GPIO_Port, BTN_UP_Pin);
    int ButtonStateCurrentBACK = HAL_GPIO_ReadPin(BTN_DOWN_GPIO_Port, BTN_DOWN_Pin);
    int ButtonStateCurrentLEFT = HAL_GPIO_ReadPin(BTN_LEFT_GPIO_Port, BTN_LEFT_Pin);
    int ButtonStateCurrentRIGHT = HAL_GPIO_ReadPin(BTN_RIGHT_GPIO_Port, BTN_RIGHT_Pin);
    //moving forwards if no wall is infront the player
    if (ButtonStateCurrentBACK)
    {
      if(worldMap[(int)(posX + dirX * moveSpeed)][(int)posY] == false) posX += dirX * moveSpeed;
      if(worldMap[(int)posX][(int)(posY + dirY * moveSpeed)] == false) posY += dirY * moveSpeed;
    }
    //moving backwards if no wall is behind the player
    if (ButtonStateCurrentUP)
    {
      if(worldMap[(int)(posX - dirX * moveSpeed)][(int)posY] == false) posX -= dirX * moveSpeed;
      if(worldMap[(int)posX][(int)(posY - dirY * moveSpeed)] == false) posY -= dirY * moveSpeed;
    }
    //rotate to the right
    if (ButtonStateCurrentLEFT)
    {
      float oldDirX = dirX;
      float cosvalue = cosf(-rotSpeed);
      float sinvalue = sinf(-rotSpeed);
      dirX = dirX * cosvalue - dirY * sinvalue;
      dirY = oldDirX * sinvalue + dirY * cosvalue;
      float oldPlaneX = planeX;
      planeX = planeX * cosvalue - planeY * sinvalue;
      planeY = oldPlaneX * sinvalue + planeY * cosvalue;
    }
    //rotate to the left
    if (ButtonStateCurrentRIGHT)
    {
      float oldDirX = dirX;
      float cosvalue = cosf(rotSpeed);
      float sinvalue = sinf(rotSpeed);
      dirX = dirX * cosvalue - dirY * sinvalue;
      dirY = oldDirX * sinvalue + dirY * cosvalue;
      float oldPlaneX = planeX;
      planeX = planeX * cosvalue - planeY * sinvalue;
      planeY = oldPlaneX * sinvalue + planeY * cosvalue;
    }


    	//end of code//
}
/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 42;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV6;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
