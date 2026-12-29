# System blocks of the S5L8702

## Clocks

The NOR loader starts one PLL: 12 MHz × 36 / 2 = 216 MHz, taking the crystal and the register format from Rockbox. It is source 3 of every clock below. `SocClock_source_mhz` holds 216 for it too. OSOS changes sources and dividers with `SocClock_Configure`.

| Clock | Rate at `CpuSpeed_level` 0 / 1 / 2 / 3 |
|---|---|
| `SocClock_Cpu` | 216 / 108 / 36 / 18 MHz |
| `SocClock_Bus` | 108 / 54 / 18 / 9 MHz |
| `SocClock_Peripheral` | 54 / 27 / 9 / 9 MHz |
| `SocClock_Timer` | 12 MHz |

A set bit in `ClockRegister_PowerGate0` or `ClockRegister_PowerGate1` stops a block. `ClockGate_Set` changes them.

## Pins

A pin number is port x 8 + bit. `Gpio_Configure` sets the function. `Gpio_WritePin` is not safe against interrupts on the same port.

| Pin | Use |
|---|---|
| 0x06, 0x07 | piezo |
| 0x1b, 0x36, 0x52 | reset of codec, LCD, ATA drive |
| 0x34, 0x35 / 0x37 | LCD type / LCD sync interrupt |
| 0x38–0x53 / 0x40–0x49 | ATA bus / CE-ATA bus |
| 0x54, 0x56, 0x59 | TV out, headphone detect, disk kind |
| 0x72–0x75 | click wheel |
| 0x76, 0x77, 0x7b | headset remote, headset microphone, PMU interrupt |

`GpioInterrupt_Install` attaches a handler. It runs in interrupt context. `GpioInterrupt_Enable` acknowledges all pending pins of the group, so an edge on another pin can be lost.

## Timers and waits

| Timer | Use |
|---|---|
| 0 and 2 | piezo tone and its duration |
| 0 and 5 | the same on hardware 0x0013xxxx and 0x0014xxxx |
| 3 in place of 0 | the tone on hardware 0x0010xxxx from revision 6 |
| 1 / 4 | kernel tick / `Clock_GetMicroseconds` |
| 6, 7 | not used by OSOS; their interrupts are not served (read from the code) |

Do not enable an interrupt on timers 3, 4, 6 or 7: `SocTimer_HandleInterrupt` does not handle it. TODO: confirm that timer 5 reaches `SocTimer_Interrupt`; Rockbox puts it on another source.

`Clock_BusyWaitMicroseconds` holds the CPU. Tasks wait with `Scheduler_YieldOrDelay`. OSOS runs no watchdog.

## DMA and caches

Two controllers have 8 channels each. I2S audio, the LCD, `DMA_Copy` and `DMA_FillWords` use them. None of the DMA functions maintains the D-cache. New code runs after `DataCache_CleanInvalidateAll` and `InstructionCache_InvalidateAll`.
