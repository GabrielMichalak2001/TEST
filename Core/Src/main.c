/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdbool.h"
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
uint8_t data_rx[10];			//Tablica bajtów do odebrania
volatile uint8_t data_tx[10];			//Tablica bajtów do wysłania
volatile uint8_t n_byte = 0;				//Zmienna trzymająca numer ostatnio odebranego bajtu
uint8_t data_uart;				//Zmienna przechowująca odebrane bajty z przerwania
uint8_t bytes_to_send;			//Ilość bajtów do wysyłki
uint8_t byte_to_send = 0x00;	//
uint8_t bytes_to_calc_crc;		//Ilość bajtów do przeliczenia CRC
uint8_t bytes_to_read;			//Ilość bajtów do oczytania
uint8_t crc_lo;					//
uint8_t crc_hi;					//

uint16_t rx_crc;				//Zmienna trzymająca wyliczone CRC odbioru
uint16_t tx_crc;				//Tablica trzymająca sumę CRC do wysyłki

uint32_t timer_error = 0;
uint32_t error_led_timer;
uint32_t modbus_receive_error_timer;
volatile uint32_t uart_reset_timer;
volatile uint32_t timer_rx = 0;
uint32_t timer_tx_led;
uint32_t timer_rx_led;
uint32_t timer_status_led;
uint32_t timer_error_led;

bool tablica_rx[8];
bool test_crc_rx;
bool data_ready = false;
bool states_from_master[8];		//Tablica zmiennych od Master`a
bool states_to_transmit[8];		//Tablica trzymająca stan wyjść do wysłania
bool pre_lock;
bool cewka[16];


/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t rxByte;			//Zmienna dla bajtu
char rxBuffer[64];		//Tablica dla bufora
uint8_t indexa = 0;		//Zmienna dla miejsca buforu
bool flaga;				//Flaga zakończenia odbioru transmisji
uint8_t znak = '\n';


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){

	if (huart->Instance == USART1) {
	          if (rxByte == '\n' || rxByte == '\r') {
	              rxBuffer[indexa] = '\0';
	              indexa = 0;
	              flaga = true;
	          } else {
	              if (indexa < sizeof(rxBuffer) - 1) {
	                  rxBuffer[indexa++] = rxByte;
	              }
	          }

	          // Odbieraj kolejny bajt
	       //   HAL_UART_Receive_IT(&huart1, &rxByte, 1);
	      }

	      if(flaga == true){
	      	  if (strcmp(rxBuffer, "VER") == 0) {
	      	      char msg[] = "1.1";
	      	     // HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
	      	     // HAL_UART_Transmit(&huart1, &znak, 1, HAL_MAX_DELAY);
	      	  }else if (strcmp(rxBuffer, "DEV") == 0){
	      		  char msg[] = "H-MWB_O";
	      		 // HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
	      		  //HAL_UART_Transmit(&huart1, &znak, 1, HAL_MAX_DELAY);
	      	  }else if (strcmp(rxBuffer, "SN") == 0){
	      		uint8_t SN = *(uint8_t*)0x08081700;
	      		char buf[4];
	      		sprintf(buf, "%u", SN);  // konwertuje 0-255 na tekst
	      		//HAL_UART_Transmit(&huart1, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);
	      		 // HAL_UART_Transmit(&huart1, &znak, 1, HAL_MAX_DELAY);
	      	  }



	      	//SN = *(uint8_t*)0x08081700;
	      	  flaga = false;
	     }






	if(huart->Instance == USART2){
		HAL_GPIO_WritePin(RX_LED_GPIO_Port, RX_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(ERROR_LED_GPIO_Port, ERROR_LED_Pin, GPIO_PIN_RESET);
		timer_rx_led = HAL_GetTick();
        timer_rx = HAL_GetTick();
        modbus_receive_error_timer = HAL_GetTick();
        uart_reset_timer = HAL_GetTick();
        data_rx[n_byte] = data_uart;
        n_byte++;
        HAL_UART_Receive_IT(&huart2, &data_uart,1);
	}
}


uint16_t CRC16_Modbus(uint8_t *buf, uint16_t len) {
      uint16_t crc = 0xFFFF;
      for (uint16_t pos = 0; pos < len; pos++) {
          crc ^= (uint16_t)buf[pos]; // XOR bajtu do CRC
          for (uint8_t i = 0; i < 8; i++) {
              if (crc & 0x0001) {
                  crc >>= 1;
                  crc ^= 0xA001;
              } else {
                  crc >>= 1;
              }
          }
      }
      return crc;
  }
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  HAL_UART_Receive_IT(&huart2, &data_uart,1);
  //HAL_UART_Receive_IT(&huart1, &rxByte,1);


/*
  HAL_GPIO_WritePin(RELAY_1_GPIO_Port, RELAY_1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_2_GPIO_Port, RELAY_2_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_3_GPIO_Port, RELAY_3_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_4_GPIO_Port, RELAY_4_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_5_GPIO_Port, RELAY_5_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_6_GPIO_Port, RELAY_6_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_7_GPIO_Port, RELAY_7_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_8_GPIO_Port, RELAY_8_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_9_GPIO_Port, RELAY_9_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_10_GPIO_Port, RELAY_10_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_11_GPIO_Port, RELAY_11_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_12_GPIO_Port, RELAY_12_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_13_GPIO_Port, RELAY_13_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_14_GPIO_Port, RELAY_14_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_15_GPIO_Port, RELAY_15_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RELAY_16_GPIO_Port, RELAY_16_Pin, GPIO_PIN_SET);

  HAL_GPIO_WritePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(ERROR_LED_GPIO_Port, ERROR_LED_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(TX_LED_GPIO_Port, TX_LED_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RX_LED_GPIO_Port, RX_LED_Pin, GPIO_PIN_SET);
  */

  while (1)
  {
	  if(data_ready == true){
	  		  data_ready = false;
	  		  switch (data_rx[1]){
	  		  	  case 0x05:
	  		  		  bytes_to_calc_crc = 6;
	  		  		  bytes_to_read = 8;
	  		  		  break;


	  		  	  default:
	  		  		  break;
	  		  }

	  		  rx_crc = CRC16_Modbus(data_rx, bytes_to_calc_crc);

	  		  crc_lo = rx_crc & 0xFF;
	  		  crc_hi = (rx_crc >> 8) & 0xFF;

	  		  if(data_rx[0] == 1){



	  		  //Porównanie wyliczonej i odebranej sumy CRC
	  		  if(crc_lo == data_rx[bytes_to_read - 2] && crc_hi == data_rx[bytes_to_read - 1]){

	  		        modbus_receive_error_timer = HAL_GetTick();

	  			  //Przypisanie bitów wyjść do elementów tablicy
	  			  if(data_rx[1] == 0x05){
	  				  //for(int i = 0; i<8; i++){
	  				  if(data_rx[3] <=15){
	  					  cewka[data_rx[3]] = data_rx[4];
	  				  }else{
	  					  timer_error_led = HAL_GetTick();
	  					  HAL_GPIO_WritePin(ERROR_LED_GPIO_Port, ERROR_LED_Pin, GPIO_PIN_SET);
	  				  }
	  			  }

	  			  byte_to_send = 0x00;	//Zerowanie bajtu do wysyłki wartości wejść

	  			  //Sprawdzenie jakie polecenie zostało odebrane
	  			  switch (data_rx[1]){

	  			  	  case 0x05:

	  			  		  //Przypisanie odebranych bajtów do bajtów do wysłania (ECHO)
	  			  		  for(int i = 0; i<8; i++){
	  			  			  data_tx[i] = data_rx[i];
	  			  		  }
	  			  		  bytes_to_send = 8;
	  			  		  bytes_to_calc_crc = 6;
	  			  		  break;

	  			  	  default:

	  			  		  break;
	  			  		  }

	  			  tx_crc = CRC16_Modbus(data_tx, bytes_to_calc_crc);
	  			  data_tx[bytes_to_send - 2] = tx_crc & 0xFF;
	  			  data_tx[bytes_to_send - 1] = (tx_crc >> 8) & 0xFF;

	  			  //Wyłączenie przerwań z USART2
	  			  HAL_GPIO_WritePin(TX_LED_GPIO_Port, TX_LED_Pin, GPIO_PIN_SET);
	  			  timer_tx_led = HAL_GetTick();
	  			  HAL_Delay(5);
	  			  HAL_UART_AbortReceive(&huart2);
	  			  HAL_UART_Transmit(&huart2, &data_tx, bytes_to_send, HAL_MAX_DELAY);
	  			  while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_TC) == RESET);
	  			  HAL_UART_Receive_IT(&huart2, &data_uart,1);
	  			  n_byte = 0;

	  		  }else{
	  			  //Wyjebka CRC błędne
	  		  }

	  		  }
	  	  }

	  //obsługa io

	  if(cewka[0] == true){
		  HAL_GPIO_WritePin(RELAY_1_GPIO_Port, RELAY_1_Pin, GPIO_PIN_SET);
	  }else{
		  HAL_GPIO_WritePin(RELAY_1_GPIO_Port, RELAY_1_Pin, GPIO_PIN_RESET);
	  }

	  if(cewka[1] == true){
	  		  HAL_GPIO_WritePin(RELAY_2_GPIO_Port, RELAY_2_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_2_GPIO_Port, RELAY_2_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[2] == true){
	  		  HAL_GPIO_WritePin(RELAY_3_GPIO_Port, RELAY_3_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_3_GPIO_Port, RELAY_3_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[3] == true){
	  		  HAL_GPIO_WritePin(RELAY_4_GPIO_Port, RELAY_4_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_4_GPIO_Port, RELAY_4_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[4] == true){
	  		  HAL_GPIO_WritePin(RELAY_5_GPIO_Port, RELAY_5_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_5_GPIO_Port, RELAY_5_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[5] == true){
	  		  HAL_GPIO_WritePin(RELAY_6_GPIO_Port, RELAY_6_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_6_GPIO_Port, RELAY_6_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[6] == true){
	  		  HAL_GPIO_WritePin(RELAY_7_GPIO_Port, RELAY_7_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_7_GPIO_Port, RELAY_7_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[7] == true){
	  		  HAL_GPIO_WritePin(RELAY_8_GPIO_Port, RELAY_8_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_8_GPIO_Port, RELAY_8_Pin, GPIO_PIN_RESET);
	  	  }

	  if(cewka[8] == true){
	  		  HAL_GPIO_WritePin(RELAY_9_GPIO_Port, RELAY_9_Pin, GPIO_PIN_SET);
	  	  }else{
	  		  HAL_GPIO_WritePin(RELAY_9_GPIO_Port, RELAY_9_Pin, GPIO_PIN_RESET);
	  	  }

	  	  if(cewka[9] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_10_GPIO_Port, RELAY_10_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_10_GPIO_Port, RELAY_10_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[10] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_11_GPIO_Port, RELAY_11_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_11_GPIO_Port, RELAY_11_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[11] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_12_GPIO_Port, RELAY_12_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_12_GPIO_Port, RELAY_12_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[12] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_13_GPIO_Port, RELAY_13_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_13_GPIO_Port, RELAY_13_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[13] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_14_GPIO_Port, RELAY_14_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_14_GPIO_Port, RELAY_14_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[14] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_15_GPIO_Port, RELAY_15_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_15_GPIO_Port, RELAY_15_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(cewka[15] == true){
	  	  		  HAL_GPIO_WritePin(RELAY_16_GPIO_Port, RELAY_16_Pin, GPIO_PIN_SET);
	  	  	  }else{
	  	  		  HAL_GPIO_WritePin(RELAY_16_GPIO_Port, RELAY_16_Pin, GPIO_PIN_RESET);
	  	  	  }

	  	  if(HAL_GetTick() - timer_status_led >= 500){
	  		  HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
	  		  timer_status_led = HAL_GetTick();
	  	  }

	  	  if(HAL_GetTick() - timer_tx_led >= 20){
	  		  HAL_GPIO_WritePin(TX_LED_GPIO_Port, TX_LED_Pin, GPIO_PIN_RESET);
	  	  }

	  	  if(HAL_GetTick() - timer_rx_led >= 20){
	  		  HAL_GPIO_WritePin(RX_LED_GPIO_Port, RX_LED_Pin, GPIO_PIN_RESET);
	  	  }

	  	  if(HAL_GetTick() - timer_error_led >= 20){
	  		  HAL_GPIO_WritePin(ERROR_LED_GPIO_Port, ERROR_LED_Pin, GPIO_PIN_RESET);
	  	  }





	  	  //Obsługa "błędów"

	  	  if(n_byte > 0 && HAL_GetTick() - timer_rx >= 5 ){
	  		  data_ready = true;
	  		  n_byte = 0;
	  	  }

	  	  //Ponowne uruchomienie przerwań uart2
	  	  if(HAL_GetTick() - uart_reset_timer >= 30){
	  		  HAL_UART_Receive_IT(&huart2, &data_uart,1);
	  	  }

	  	  //Brak komunikacji MODBUS
	  	  if(HAL_GetTick() - modbus_receive_error_timer >= 200){
	  		  if(HAL_GetTick() - error_led_timer >= 200){
	  			  //HAL_GPIO_TogglePin(ERROR_LED_GPIO_Port, ERROR_LED_Pin);
	  		  error_led_timer = HAL_GetTick();
	  		  }
	  	  }else{
	  	  }

	  	  if(n_byte > 8){
	  		  n_byte = 0;
	  	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLLMUL_4;
  RCC_OscInitStruct.PLL.PLLDIV = RCC_PLLDIV_2;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_2;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_RS485Ex_Init(&huart2, UART_DE_POLARITY_HIGH, 30, 30) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, RELAY_1_Pin|RELAY_2_Pin|RELAY_3_Pin|RELAY_4_Pin
                          |RELAY_5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, RELAY_6_Pin|RELAY_7_Pin|RELAY_8_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, STATUS_LED_Pin|RX_LED_Pin|TX_LED_Pin|ERROR_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, RELAY_9_Pin|RELAY_10_Pin|RELAY_11_Pin|RELAY_12_Pin
                          |RELAY_13_Pin|RELAY_14_Pin|RELAY_15_Pin|RELAY_16_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : RELAY_1_Pin RELAY_2_Pin RELAY_3_Pin RELAY_4_Pin
                           RELAY_5_Pin */
  GPIO_InitStruct.Pin = RELAY_1_Pin|RELAY_2_Pin|RELAY_3_Pin|RELAY_4_Pin
                          |RELAY_5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : RELAY_6_Pin RELAY_7_Pin RELAY_8_Pin */
  GPIO_InitStruct.Pin = RELAY_6_Pin|RELAY_7_Pin|RELAY_8_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : STATUS_LED_Pin RX_LED_Pin TX_LED_Pin ERROR_LED_Pin */
  GPIO_InitStruct.Pin = STATUS_LED_Pin|RX_LED_Pin|TX_LED_Pin|ERROR_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : RELAY_9_Pin RELAY_10_Pin RELAY_11_Pin RELAY_12_Pin
                           RELAY_13_Pin RELAY_14_Pin RELAY_15_Pin RELAY_16_Pin */
  GPIO_InitStruct.Pin = RELAY_9_Pin|RELAY_10_Pin|RELAY_11_Pin|RELAY_12_Pin
                          |RELAY_13_Pin|RELAY_14_Pin|RELAY_15_Pin|RELAY_16_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
#ifdef USE_FULL_ASSERT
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
