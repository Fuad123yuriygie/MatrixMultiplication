#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

#define BLINK_GPIO 2
#define N 4

static const char *TAG = "MAIN_APP";

/**
 * @brief Matrix multiplication function
 * @param A First matrix
 * @param B Second matrix
 * @param C Result matrix
 */
void matrix_multiply(const int16_t A[N][N], const int16_t B[N][N],
                     int16_t C[N][N]) {
  for (uint8_t i = 0; i < N; i++) {
    for (uint8_t j = 0; j < N; j++) {
      int32_t sum = 0; // Avoid overflow
      // Unroll inner loop for n=4
      sum += A[i][0] * B[0][j];
      sum += A[i][1] * B[1][j];
      sum += A[i][2] * B[2][j];
      sum += A[i][3] * B[3][j];
      C[i][j] = (int16_t)sum;
    }
  }
}

/**
 * @brief Matrix multiplication task
 * Performs matrix multiplication and prints the result.
 */
void matrix_task(void *pvParameter) {
  int16_t A[N][N] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {1, 0, 1, 0}, {0, 1, 0, 1}};
  int16_t B[N][N] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
  int16_t C[N][N];

  while (1) {
    printf("\n--- Starting Matrix Multiplication Task ---\n");
    matrix_multiply(A, B, C);

    printf("Result Matrix C:\n");
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        printf("%5d ", C[i][j]);
      }
      printf("\n");
    }
    printf("--------------------------------------------\n");

    vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
}

/**
 * @brief Heartbeat blink task
 * Provides visual feedback that the ESP32 is running.
 */
static void blink_task(void *params) {
  gpio_reset_pin(BLINK_GPIO);
  gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

  while (1) {
    gpio_set_level(BLINK_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(BLINK_GPIO, 0);
    vTaskDelay(pdMS_TO_TICKS(rand() % 5000));
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "===========================================");
  ESP_LOGI(TAG, "        Matrix Multiplication Example      ");
  ESP_LOGI(TAG, "===========================================");
  // Create the blink task
  xTaskCreate(&blink_task, "blink_task", 2048, NULL, 5, NULL);

  // Create the matrix multiplication task
  xTaskCreate(&matrix_task, "matrix_task", 4096, NULL, 5, NULL);
}
