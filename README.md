# PIC16F877A Embedded Systems Projects

This repository contains a comprehensive collection of **PIC16F877A microcontroller projects** developed during an embedded systems class using **MPLAB X IDE** and the **XC8 compiler**.  
Projects demonstrate key peripherals, drivers, communication protocols, and multitasking concepts.

---

## 🛠 Hardware Used (Common Across Projects)

- PIC16F877A (40‑pin DIP)
- 16x2 LCD (HD44780 controller, 8‑bit/4‑bit mode)
- 4x4 Keypad
- 7‑Segment Displays (Common Cathode/Anode)
- Potentiometers (for ADC input)
- Resistors (pull‑up/down), LEDs, Buttons
- DS1307 RTC (I2C)
- Arduino (for UART/SPI/I2C)
- Oscillator: 4MHz / 20MHz Crystal

---

## 🎥 Demo Videos

- **class_interupt.mp4** → Interrupts  
- **driver_adc_lcd_pwm_compressed.mp4** → ADC → LCD → PWM chain  
- **memory_map_pull_up.mp4** → Memory mapping & pull‑ups  
- **taskclass.mp4** → Task management  

*(All videos are tracked with Git LFS)*

---

## 📂 Project Categories

### Basics & Timers
- **class1.X** → Basic LED blinking with delays  
- **class.X** → PORTC LED control, init functions  
- **Learning.X** → MPLAB X + PIC intro  
- **practice_1.X** → Basic practice  
- **timer_class.X** → Timer interrupts/config  
- **timer_preload.X** → Timer with preload for precise delays  
- **pull_down.X** → Pull‑down resistor demo  
- **memory_map_pull_up.X** → Memory mapping, PORTB pull‑ups  

### Displays & Output
- **lcd.X** → 8‑bit LCD driver (commands 0x38, cursor, clear)  
- **class_lcd.X** → LCD interfacing demo  
- **seven_segment.X** → Basic 7‑segment control  
- **seven_segment_anode.X** → Common anode 7‑segment  
- **seven_cathode.X** → Common cathode 7‑segment  

### ADC, PWM & Sensors
- **adc.X** → Single/dual ADC read, LCD display  
- **adc_twochannel.X** → Dual‑channel ADC + LCD  
- **pwm_task.X** → PWM generation (CCP1)  
- **driver.X** → Modular drivers (ADC, PWM, LCD)  
- **drivers_application.X** → ADC → LCD → PWM chaining  
- **pwm_adc_lcd.X** → Integrated ADC‑PWM‑LCD feedback loop  
- **battery.X** → Battery voltage monitoring via ADC + LCD  

### Communications
- **aurdino/** → Arduino I2C EEPROM, UART, SPI sketches  
- **pic_uart_aurdino.X** → PIC UART master to Arduino  
- **spi_master.X / spi_protocol.X / spi_receiver.X** → SPI demos  
- **master.X / slave.X / master_task.X / slave_task.X** → I2C/SPI master‑slave pairs  

### Advanced Peripherals & Tasks
- **external_interrupt.X / class_interupt.X** → External/internal interrupts  
- **keypad_interfacing.X** → 4x4 keypad scanning + display  
- **rtc_task.X** → DS1307 RTC read via I2C + 4‑bit LCD  
- **lcd_batter_task.X** → Multitasking LCD + battery  
- **lcd_task4.X** → Advanced LCD + dual ADC display  
- **example.X** → LCD arithmetic display (sum)  
- **task.X / task1.X** → General tasks  
- **venkat.X/** → Custom/student project  

---

## 🚀 Getting Started

1. Install **MPLAB X IDE** + **XC8 Compiler** (free from Microchip).  
2. Open any `.X` project folder in MPLAB X.  
3. **Clean & Build** → Generate `dist/default/production/*.hex`.  
4. Flash HEX to PIC16F877A using **PICkit 3/4** or similar programmer.  
5. Connect hardware per project (schematics in `circuit/` folder if available).  
6. Run demos and watch `.mp4` videos for expected behavior.

---

## 📌 Notes

- All projects use XC8 `stdio.h`, delays, and peripheral libraries.  
- Code follows best practices: modular drivers, calibrated ADC/PWM scaling, LCD utilities.  
- Demo videos are tracked with Git LFS.  

---

## 🎉 Happy Embedding!

Explore, modify, and extend these projects to deepen your understanding of embedded systems with the PIC16F877A microcontroller.
