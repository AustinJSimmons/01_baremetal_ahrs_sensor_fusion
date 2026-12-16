# Project 1: Bare-Metal Sensor-Fusion AHRS & Hardware Calibration Suite

## Target Hardware & Conflict-Free Pinout (`STM32F446RE`)
| Subsystem | Bus / Timer | Pins | Notes |
| :--- | :--- | :--- | :--- |
| Debug Console | USART2 | `PA2` (TX), `PA3` (RX) | ST-LINK VCP (`SB13/SB14` closed) |
| MPU6050 + SSD1306 OLED | I2C1 + DMA | `PB8` (SCL/D15), `PB9` (SDA/D14) | `0x68` & `0x3C`; keep DMP OFF |
| Bourns PEC11R Encoder | TIM3 4x + EXTI | `PA6` (CH1), `PA7` (CH2), `PB0` (SW) | 10 kOhm + 10 nF RC debounce |
| Common-Anode RGB LED | TIM1 PWM | `PA8`, `PA9`, `PA10` | 3.3V anode + 220-330 Ohm cathode resistors |

## Weeks 1-6 Milestone Checklist
- [ ] **Week 1:** CMake + `arm-none-eabi-gcc` (`-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard`), 180 MHz RCC, USART2 console, DWT cycle counter, PulseView baseline.
- [ ] **Week 2:** Bare-metal / LL I2C1 + DMA 14-byte burst MPU6050 driver @ 500 Hz + SDA stuck-low 9-clock bus recovery.
- [ ] **Week 3:** SSD1306 non-blocking 1024-byte framebuffer + TIM3 4x encoder page switching + inverted RGB status PWM.
- [ ] **Week 4:** Python overlapping Allan variance (ARW + BI) & 6-face accelerometer calibration emitting `algo/cal_params.h`.
- [ ] **Week 5:** Pure-C Quaternion EKF (`CMSIS-DSP`) vs. complementary filter benchmarked via `DWT->CYCCNT`.
- [ ] **Week 6:** README benchmarks, PulseView traces in `docs/captures/`, 90-sec demo video, tag `v1.0.0`.

## Definition of Done Metrics (Fill In As You Build)
- **EKF step cycles (`DWT->CYCCNT`):** `___ cycles (___ us @ 180 MHz)`
- **Flash / RAM footprint (`.map`):** `.text = ___ B`, `.data = ___ B`, `.bss = ___ B`
- **Stationary attitude drift (10 min):** Pre-cal `___ deg` -> Post-cal `___ deg`
