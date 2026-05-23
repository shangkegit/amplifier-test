/*
 * MAX98357 I2S Amplifier Test (PlatformIO)
 * Board: ESP32-S3
 * 
 * DIN=GPIO7, BCLK=GPIO15, LRC=GPIO16
 */

#include <Arduino.h>
#include "driver/i2s.h"

#define I2S_NUM         I2S_NUM_0
#define I2S_SAMPLE_RATE 24000
#define I2S_DOUT        7
#define I2S_BCLK        15
#define I2S_LRCK        16
#define BUFFER_LEN      256
#define TONE_FREQ       440

int16_t sine_wave[BUFFER_LEN];

void generate_sine() {
  for (int i = 0; i < BUFFER_LEN; i++) {
    sine_wave[i] = (int16_t)(32767.0 * sin(2.0 * M_PI * TONE_FREQ * i / I2S_SAMPLE_RATE));
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("MAX98357 Amplifier Test");
  Serial.printf("DOUT=GPIO%d, BCLK=GPIO%d, LRCK=GPIO%d\n", I2S_DOUT, I2S_BCLK, I2S_LRCK);

  generate_sine();

  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = I2S_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = BUFFER_LEN,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0,
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRCK,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE,
  };

  ESP_ERROR_CHECK(i2s_driver_install(I2S_NUM, &i2s_config, 0, NULL));
  ESP_ERROR_CHECK(i2s_set_pin(I2S_NUM, &pin_config));
  ESP_ERROR_CHECK(i2s_start(I2S_NUM));

  Serial.println("I2S OK! Playing beep pattern...");

  while (true) {
    // Beep 500ms
    unsigned long start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_write(I2S_NUM, sine_wave, BUFFER_LEN * 2, &written, portMAX_DELAY);
    }
    // Silence 500ms
    int16_t zeros[BUFFER_LEN] = {0};
    start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_write(I2S_NUM, zeros, BUFFER_LEN * 2, &written, portMAX_DELAY);
    }
  }
}

void loop() {}
