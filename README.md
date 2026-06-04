# M480BSP_LwIP_webserver

Standalone M487 lwIP web server application demo.

Update: `2026/06/04`

## Overview

- MCU / Series: `M480 / M487JIDAE`
- Board: `PFM-M487`
- Toolchain: `Keil uVision5 / ArmClang`
- Purpose:
  - boot directly from APROM base `0x00000000`
  - provide a simple lwIP HTTP dashboard
  - display live `ADC`, `GPIO input`, `GPIO output`, and `PWM`
  - keep the project as a pure application demo

## Hardware

- Debug UART:
  - `UART0`
  - `PB12`, `PB13`
- Main peripheral(s):
  - `EMAC RMII`
  - `GPIO`
  - `EADC`
  - `EPWM`
- Test equipment:
  - `serial terminal`
  - `PC browser`
  - `Nu-Link / ICP tool`
  - optional `oscilloscope / logic analyzer` for PWM observation

## Pin Map

| Function | Pin | Direction | Note |
| --- | --- | --- | --- |
| `UART0_RXD` | `PB12` | Input | application debug log |
| `UART0_TXD` | `PB13` | Output | application debug log |
| `SW2` | `PG15` | Input | GPIO input demo, pressed = low |
| `LED_Y` | `PH1` | Output | GPIO output demo, active-low |
| `ADC0` | `PB8` | Input | `EADC0_CH8` |
| `ADC1` | `PB9` | Input | `EADC0_CH9` |
| `PWM_OUT` | `PB6` | Output | `EPWM1_CH5` |
| `EMAC_RMII_RXERR` | `PA6` | Input | RMII |
| `EMAC_RMII_CRSDV` | `PA7` | Input | RMII |
| `EMAC_RMII_RXD1` | `PC6` | Input | RMII |
| `EMAC_RMII_RXD0` | `PC7` | Input | RMII |
| `EMAC_RMII_REFCLK` | `PC8` | Input | RMII |
| `EMAC_RMII_MDC` | `PE8` | Output | RMII |
| `EMAC_RMII_MDIO` | `PE9` | I/O | RMII |
| `EMAC_RMII_TXD0` | `PE10` | Output | RMII |
| `EMAC_RMII_TXD1` | `PE11` | Output | RMII |
| `EMAC_RMII_TXEN` | `PE12` | Output | RMII |

## Build Environment

- BSP / SDK: `Nuvoton M480 BSP`
- IDE / compiler: `Keil uVision5 + ArmClang`
- Project path:
  - [`SampleCode/Template/AP`](SampleCode/Template/AP)
- Output image:
  - `APROM_application.axf`
  - `APROM_application.hex`
  - `APROM_application.bin`

## Project Layout

- application entry:
  - [`SampleCode/Template/AP/main.c`](SampleCode/Template/AP/main.c)
- application HTTP server:
  - [`SampleCode/Template/AP/http_server.c`](SampleCode/Template/AP/http_server.c)
- generated embedded web assets:
  - [`SampleCode/Template/AP/http_fs.c`](SampleCode/Template/AP/http_fs.c)
- editable HTML assets:
  - [`SampleCode/Template/AP/html/index.html`](SampleCode/Template/AP/html/index.html)
- static network configuration:
  - [`SampleCode/Template/AP/comm_config.h`](SampleCode/Template/AP/comm_config.h)
- common memory map:
  - [`SampleCode/Template/memory_map.h`](SampleCode/Template/memory_map.h)

## Memory Mapping

- APROM total:
  - `0x00000000 ~ 0x0007FFFF` (`512KB`)
- application image:
  - `0x00000000 ~ 0x0007FFFF`
- SRAM total:
  - `0x20000000 ~ 0x20027FFF` (`160KB`)
- application link address:
  - `0x00000000`

Source of truth:

- [`SampleCode/Template/memory_map.h`](SampleCode/Template/memory_map.h)

```c
#define APROM_BASE_ADDR      (0x00000000UL)
#define APROM_SIZE_BYTES     (0x00080000UL)
#define APP_START_ADDR       (APROM_BASE_ADDR)
#define APP_SIZE_BYTES       (APROM_SIZE_BYTES)

#define SRAM_BASE_ADDR       (0x20000000UL)
#define SRAM_SIZE_BYTES      (0x00028000UL)
```

## Network Configuration

Application network settings are fixed in [`SampleCode/Template/AP/comm_config.h`](SampleCode/Template/AP/comm_config.h):

- MCU IP:
  - `192.168.0.2`
- Mask:
  - `255.255.255.0`
- Gateway:
  - `192.168.0.1`
- HTTP port:
  - `80`

Direct PC connection example:

- PC IP:
  - `192.168.0.10`
- PC Mask:
  - `255.255.255.0`
- PC Gateway:
  - empty or `192.168.0.1`

Windows static IPv4 example:

![Windows Ethernet Config](windows_ethernet_config.jpg)

## Application Feature Summary

- standalone application at APROM base `0x00000000`
- lwIP HTTP dashboard at:
  - `http://192.168.0.2/`
- live telemetry cards:
  - `ADC0 / PB8`
  - `ADC1 / PB9`
  - `Runtime`
  - `GPIO`
  - `PWM / PB6`
  - `Raw JSON`
- board control:
  - `PH1 LED_Y` output toggle
  - `PG15 SW2` input state display
  - `PB6 / EPWM1_CH5` PWM frequency and duty update
- ADC display:
  - raw count
  - converted voltage
  - band-gap based VREF estimation
- UART maintenance command:
  - `X/x/Z/z`: reset MCU

## Firmware Behavior

### Power-on

- MCU starts directly from APROM base
- system clock, UART, SysTick, timer service, and HTTP server are initialized
- UART prints reset source, application banner, HTTP URL, and link status
- HTTP service listens on port `80`

### Web Behavior

- URL:
  - `http://192.168.0.2/`
- runtime section:
  - shows uptime seconds
  - shows current ADC VREF estimation
  - shows band-gap raw count
  - shows HTTP polling status
- GPIO section:
  - toggles `PH1 LED_Y`
  - reads `PG15 SW2`
- PWM section:
  - controls frequency range from `100 Hz` to `10000 Hz`
  - controls duty range from `0 %` to `100 %`
- Raw JSON section:
  - shows current telemetry payload returned by `GET /status`

## Web API

- `GET /`
  - main dashboard page
- `GET /status`
  - current telemetry in JSON
- `POST /gpio`
  - body: `state=0` or `state=1`
- `POST /pwm`
  - body: `freq=<hz>&duty=<percent>`

Current JSON payload fields:

- `adc0`
- `adc1`
- `adc0_mv`
- `adc1_mv`
- `adc_bg_raw`
- `adc_vref_mv`
- `gpio_out`
- `gpio_in`
- `pwm_freq`
- `pwm_duty`
- `uptime_sec`

## Build and Program

1. Open [`SampleCode/Template/AP/Keil/Template.uvprojx`](SampleCode/Template/AP/Keil/Template.uvprojx).
2. Build the `Template` target.
3. Program the generated image to APROM base `0x00000000`.
4. Configure the PC Ethernet adapter to the same subnet.
5. Open `http://192.168.0.2/` in a browser.
6. Verify ADC readback, GPIO input/output, and PWM control.

Programming note:

- the application is linked directly at `0x00000000`
- after-build keeps only the binary export step:
  - `fromelf --bin ".\obj\@L.axf" --output ".\obj\APROM_application.bin"`
- no extra image post-processing tool is required
- no `SRecord` dependency

## Main Web UI

Application dashboard overview:

![Web Main 1](web_app_main_1.jpg)

Lower half including GPIO, PWM, and Raw JSON:

![Web Main 2](web_app_main_2.jpg)

## GPIO Demo

The GPIO card controls `PH1 LED_Y` and reports the current `PG15 SW2` input state.

`LED_Y` on, `SW2` released:

![Web GPIO 1](web_app_gpio_1.jpg)

`SW2` pressed indication:

![Web GPIO 2](web_app_gpio_2.jpg)

## PWM Demo

Default PWM setting:

![Web PWM 1](web_app_pwm_1.jpg)

![LA PWM 1](LA_app_PWM_1.jpg)

Example: `3000 Hz`, `70 %` duty:

![Web PWM 2](web_app_pwm_2.jpg)

![LA PWM 2](LA_app_PWM_2.jpg)

Example: `8000 Hz`, `30 %` duty:

![Web PWM 3](web_app_pwm_3.jpg)

![LA PWM 3](LA_app_PWM_3.jpg)


## PC-side Connectivity Check

Simple host-side network test by pinging the target IP:

![PC Tool Ping](pc_tool_ping_mcu_web_server.jpg)

Example PC utility window showing direct IP entry and TCP connectivity:

![PC Tool](pc_tool.jpg)

## UART Log

Typical power-on and link-up UART log:

![Power On Log](log_power_on.jpg)

Key messages:

- reset source report
- application banner
- HTTP URL
- Ethernet link down / up transition
- HTTP server listening message
- UART reset key map

## Notes

- This repository is now a pure application demo workspace.
- The README focuses only on the current lwIP application behavior, build flow, and demo results.
