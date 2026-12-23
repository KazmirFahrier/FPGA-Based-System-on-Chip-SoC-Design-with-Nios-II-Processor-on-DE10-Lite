# Lab Notebook Corrections

`LabNotebook.pdf` is kept as it was written during the course. This page corrects statements in it that do not match the design files, the source code, or the notebook's own results. Page numbers are PDF page numbers.

## Earlier labs

| Page | The notebook says | Correction |
| ---: | --- | --- |
| 18 | The binary-to-BCD lab uses 177 of 360 registers and 0 pins. | 177 of 360 is the pin count. The circuit is combinational and uses no registers, as page 21 says. |
| 20, 21 | The first lab uses 185 registers. | 185 of 360 is the pin count. The lab uses 40 registers, as page 10 says. |
| 36 | The PWM steps go from 0% to 100%. | Three switches give 0% to 87.5% in steps of 12.5%, as the table on the same page shows. |
| 40, 41 | The ADC input range is 0 to 3.3 V, so 1.0 V reads about 1240. | The DE10-Lite scales its analog inputs so that 5 V is full scale. 1.0 V reads about 819 (1.0 / 5.0 x 4095). |
| 40 | The ADC sampling rate is 10 MHz. | 10 MHz is the ADC clock. The MAX 10 ADC takes at most 1 million samples per second. |

## Nios II system

| Page | The notebook says | Correction |
| ---: | --- | --- |
| 45, 46 | `altpll_1` drives the ADC and the JTAG bridge. | `altpll_1` drives only the ADC. The JTAG-to-Avalon master runs directly from the 10 MHz board clock. |
| 46, 47 | Interrupts: timer 0, JTAG UART 1, ADC 2, SPI 3, switches 4. | `Embed.qsys` assigns SPI 0, ADC 1, timer 2, JTAG UART 3, switches 4. |
| 47 | The switches, accelerometer, ADC and their interrupts were tested through the processor. | The firmware in this repository does not contain code for these tests. It uses the processor, SDRAM, timer, JTAG UART and LEDs only. |
| 51 | All peripherals, including switches, SPI, ADC and interrupts, were tested, and interrupts were prioritized as expected. | Same as page 47: the firmware in this repository contains no code for these tests. |
| 55 | All hardware and software functions were verified. | The software part of the lab ran the LED counter, so it covers the processor, SDRAM, timer, JTAG UART and LEDs. |
| 55 | Fmax and logic utilization are left blank. | 105.89 MHz for the 80 MHz processor clock (slow 85C corner) and 11,461 of 49,760 logic elements (23%), as page 51 shows. |
| 56 | Fmax is 50 MHz. | See the line above. |
| 56 | ALMs 45%, registers 32%, memory blocks 10%. | MAX 10 devices have logic elements, not ALMs. The compile report shows 23% of the logic elements and 45% of the memory bits. |
| 57 | The LED sequence can be paused and resumed from the keyboard. | The program has no pause command. |
| 61, 62 | Software controls the 7-segment displays. | The Nios II system has no 7-segment port, so the program cannot control them. |
| 61 | The processor runs at 50 MHz. | It runs at 80 MHz. 50 MHz is the board clock that feeds the PLL. |
| 61 | The clock can be raised to 100 MHz or more. | This was not shown. The 105.89 MHz limit is for a speed grade 6 part, and the board has the slower grade 7. |
