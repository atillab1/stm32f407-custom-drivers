# 017 – Nextion HMI display control

A Nextion touch display on USART3. Four buttons on the display toggle the four LEDs, and the board
sends the LED state and a seconds/minutes/hours clock back to the display. It combines the
[`uart`](../drivers/uart/) and [`nextion_hmi`](../drivers/nextion_hmi/) drivers with the
software timer from [`022_Software_Timer`](../022_Software_Timer/).

## Configuration

| Setting | Value |
|---|---|
| System clock | HSI **16 MHz**, no PLL |
| USART3 | **PB10** TX → display RX, **PB11** RX ← display TX, **115200** 8N1, RXNE/TXE interrupts |
| TIM10 | Prescaler 15, period 999 → update interrupt every **1 ms** (software timer tick) |
| LEDs | PD12, PD13, PD14, PD15 |

The display's baud rate has to match: set `bauds=115200` in the Nextion project (the factory
default is 9600). Connect GND between the board and the display.

## Display page

| Component | ID | Use |
|---|---|---|
| Buttons | 2, 3, 4, 5 | Toggle PD12, PD13, PD14, PD15 on press (Send Component ID on **Touch Press Event**) |
| `va0` | – | LED state as a bit mask: bit 0 = PD12 … bit 3 = PD15 |
| `n0`, `n1`, `n2` | – | Seconds, minutes, hours; sent once per second |
| `g0` | – | Scrolling text; shows `Hello!World` at start-up |

## How it works

`USART3_IRQHandler()` in `stm32f4xx_it.c` puts every received byte into `uartCbIn` and sends the
bytes waiting in `uartCbOut`. The main loop calls `Nextion_Process()`; when a press event arrives
it toggles the LED that belongs to the component ID and sends the new LED mask to `va0`. Every
second the software timer advances the clock and sends it to the display.
