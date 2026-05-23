/*
 * MAX98357 I2S Amplifier Test (PlatformIO)
 * Board: ESP32-S3 (goouuu-esp32-s3-cam)
 * 
 * DIN=GPIO7, BCLK=GPIO15, LRC=GPIO16
 * LED=GPIO48 (builtin, active low on most S3 boards)
 */

#include <Arduino.h>
#include "driver/i2s.h"

#define I2S_PORT        I2S_NUM_0
#define I2S_SAMPLE_RATE 24000
#define I2S_DOUT        7
#define I2S_BCLK        15
#define I2S_LRCK        16
#define LED_PIN         48
#define BUFFER_LEN      256
#define TONE_FREQ       440

int16_t sine_wave[BUFFER_LEN];

void generate_sine() {
  for (int i = 0; i < BUFFER_LEN; i++) {
    sine_wave[i] = (int16_t)(32767.0 * sin(2.0 * M_PI * TONE_FREQ * i / I2S_SAMPLE_RATE));
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  // Fast blink to show program is running
  for (int i = 0; i < 10; i++) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(100);
  }
  digitalWrite(LED_PIN, LOW); // LED on

  Serial.begin(115200);
  delay(500);
  Serial.println("=== MAX98357 Amplifier Test ===");
  Serial.printf("DOUT=GPIO%d, BCLK=GPIO%d, LRCK=GPIO%d\n", I2S_DOUT, I2S_BCLK, I2S_LRCK);

  generate_sine();

  i2s_config_t i2s_config = {};
  i2s_config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  i2s_config.sample_rate = I2S_SAMPLE_RATE;
  i2s_config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  i2s_config.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
  i2s_config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  i2s_config.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  i2s_config.dma_buf_count = 8;
  i2s_config.dma_buf_len = BUFFER_LEN;
  i2s_config.use_apll = false;
  i2s_config.tx_desc_auto_clear = true;
  i2s_config.fixed_mclk = 0;

  i2s_pin_config_t pin_config = {};
  pin_config.bck_io_num = I2S_BCLK;
  pin_config.ws_io_num = I2S_LRCK;
  pin_config.data_out_num = I2S_DOUT;
  pin_config.data_in_num = I2S_PIN_NO_CHANGE;

  esp_err_t err;

  err = i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  Serial.printf("i2s_driver_install: %s\n", esp_err_to_name(err));

  err = i2s_set_pin(I2S_PORT, &pin_config);
  Serial.printf("i2s_set_pin: %s\n", esp_err_to_name(err));

  err = i2s_start(I2S_PORT);
  Serial.printf("i2s_start: %s\n", esp_err_to_name(err));

  if (err == ESP_OK) {
    Serial.println("Playing beep pattern! Listen for sound...");
  }

  while (true) {
    // LED blink = playing
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));

    // Beep 500ms
    unsigned long start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_write(I2S_PORT, sine_wave, BUFFER_LEN * 2, &written, portMAX_DELAY);
    }
    // Silence 500ms
    int16_t zeros[BUFFER_LEN] = {0};
    start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_write(I2S_PORT, zeros, BUFFER_LEN * 2, &written, portMAX_DELAY);
    }
  }
}

void loop() {}
