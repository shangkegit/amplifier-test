/*
 * MAX98357 I2S Amplifier Test
 * Board: ESP32-S3 (goouuu-esp32-s3-cam)
 * 
 * Pin mapping:
 *   MAX98357 DIN  -> GPIO7  (I2S Data)
 *   MAX98357 BCLK -> GPIO15 (I2S Bit Clock)
 *   MAX98357 LRC  -> GPIO16 (I2S Word Select)
 *   MAX98357 GAIN -> GND   (9dB gain)
 *   MAX98357 SD   -> 3.3V  (enabled)
 *   MAX98357 VIN  -> 3.3V
 *   MAX98357 GND  -> GND
 * 
 * This plays a 440Hz sine wave beep pattern to verify
 * the I2S output path is working.
 * 
 * Use Arduino IDE or PlatformIO to flash.
 * Board selection: ESP32S3 Dev Module
 */

#include <driver/i2s_std.h>

#define I2S_SPK_DOUT  GPIO_NUM_7
#define I2S_SPK_BCLK  GPIO_NUM_15
#define I2S_SPK_LRCK  GPIO_NUM_16

#define SAMPLE_RATE   24000
#define BUFFER_LEN    256
#define TONE_FREQ     440

static int16_t sine_wave[BUFFER_LEN];

void generate_sine_wave() {
  for (int i = 0; i < BUFFER_LEN; i++) {
    sine_wave[i] = (int16_t)(32767.0 * sin(2.0 * M_PI * TONE_FREQ * i / SAMPLE_RATE));
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("MAX98357 Amplifier Test");
  Serial.printf("DOUT=GPIO%d, BCLK=GPIO%d, LRCK=GPIO%d\n", I2S_SPK_DOUT, I2S_SPK_BCLK, I2S_SPK_LRCK);
  Serial.printf("Sample rate: %d, Tone: %d Hz\n", SAMPLE_RATE, TONE_FREQ);

  generate_sine_wave();

  i2s_chan_handle_t tx_handle;

  i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  chan_cfg.auto_clear = true;

  ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_handle, NULL));

  i2s_std_config_t std_cfg = {
    .clk_cfg = {
      .sample_rate_hz = SAMPLE_RATE,
      .clk_src = I2S_CLK_SRC_DEFAULT,
      .mclk_multiple = I2S_MCLK_MULTIPLE_256,
    },
    .slot_cfg = {
      .data_bit_width = I2S_DATA_BIT_WIDTH_16BIT,
      .slot_bit_width = I2S_SLOT_BIT_WIDTH_AUTO,
      .slot_mode = I2S_MODE_MONO,
      .slot_mask = I2S_STD_SLOT_LEFT,
    },
    .gpio_cfg = {
      .mclk = I2S_GPIO_UNUSED,
      .bclk = I2S_SPK_BCLK,
      .ws = I2S_SPK_LRCK,
      .dout = I2S_SPK_DOUT,
      .din = I2S_GPIO_UNUSED,
      .invert_flags = {
        .mclk_inv = false,
        .bclk_inv = false,
        .ws_inv = false,
      },
    },
  };

  ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std_cfg));
  ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));

  Serial.println("I2S initialized! Playing beep pattern...");

  while (true) {
    // Beep 500ms
    unsigned long start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_channel_write(tx_handle, sine_wave, BUFFER_LEN * sizeof(int16_t), &written, portMAX_DELAY);
    }
    // Silence 500ms
    int16_t zeros[BUFFER_LEN] = {0};
    start = millis();
    while (millis() - start < 500) {
      size_t written;
      i2s_channel_write(tx_handle, zeros, BUFFER_LEN * sizeof(int16_t), &written, portMAX_DELAY);
    }
  }
}

void loop() {}
