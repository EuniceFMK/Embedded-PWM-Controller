# STM32-PWM-Lab

**Embedded C project: PWM control and frequency adjustment on STM32G031 with UART and switches**

---

## Project Overview

This project demonstrates **PWM (Pulse Width Modulation) control** on an STM32G031 microcontroller.  
It allows the user to **adjust the duty cycle and PWM frequency** using:

- **UART commands** via terminal  
- **Physical switches** connected to GPIO pins  

The project also includes:

- Real-time PWM control with timers (TIM14)  
- Terminal interface to display frequency and duty cycle  
- Interactive control through buttons and numeric input  

---

## Features

- When the project runs, **instructions are displayed on the terminal**.
- **Toggle PWM** on/off using the space bar.  
- **Adjust duty cycle**:  
  - Press `+` to increase by 5%  
  - Press `-` to decrease by 5%  
  - Press numeric keys `0-9` to set duty cycle from 0% to 90%  
- **Adjust frequency** using buttons: s1-s4 or UART letters A-E  
- **Switches** can also increase/decrease duty cycle or change frequency  
- Terminal displays **current frequency and duty cycle** continuously  

---

## Project Structure
# STM32-PWM-Lab

**Embedded C project: PWM control and frequency adjustment on STM32G031 with UART and switches**

---

## Project Overview

This project demonstrates **PWM (Pulse Width Modulation) control** on an STM32G031 microcontroller.  
It allows the user to **adjust the duty cycle and PWM frequency** using:

- **UART commands** via terminal  
- **Physical switches** connected to GPIO pins  

The project also includes:

- Real-time PWM control with timers (TIM14)  
- Terminal interface to display frequency and duty cycle  
- Interactive control through buttons and numeric input  

---

## Features

- When the project runs, **instructions are displayed on the terminal**.
- **Toggle PWM** on/off using the space bar.  
- **Adjust duty cycle**:  
  - Press `+` to increase by 5%  
  - Press `-` to decrease by 5%  
  - Press numeric keys `0-9` to set duty cycle from 0% to 90%  
- **Adjust frequency** using buttons: s1-s4 or UART letters A-E  
- **Switches** can also increase/decrease duty cycle or change frequency  
- Terminal displays **current frequency and duty cycle** continuously  

---

## Project Structure

# STM32-PWM-Lab

**Embedded C project: PWM control and frequency adjustment on STM32G031 with UART and switches**

---

## Project Overview

This project demonstrates **PWM (Pulse Width Modulation) control** on an STM32G031 microcontroller.  
It allows the user to **adjust the duty cycle and PWM frequency** using:

- **UART commands** via terminal  
- **Physical switches** connected to GPIO pins  

The project also includes:

- Real-time PWM control with timers (TIM14)  
- Terminal interface to display frequency and duty cycle  
- Interactive control through buttons and numeric input  

---

## Features

- When the project runs, **instructions are displayed on the terminal**.
- **Toggle PWM** on/off using the space bar.  
- **Adjust duty cycle**:  
  - Press `+` to increase by 5%  
  - Press `-` to decrease by 5%  
  - Press numeric keys `0-9` to set duty cycle from 0% to 90%  
- **Adjust frequency** using buttons: s1-s4 or UART letters A-E  
- **Switches** can also increase/decrease duty cycle or change frequency  
- Terminal displays **current frequency and duty cycle** continuously  

---

## Project Structure
STM32-PWM-Lab/
├─ Src/ # Source files (.c)
│ ├─ main.c
│ ├─ clock.c
│ ├─ gpio.c
│ └─ timer.c
├─ Lib/ # Library files
│ ├─ inc/ # Header files (.h)
│ │ ├─ clock.h
│ │ ├─ gpio.h
│ │ └─ timer.h
│ └─ src/ # Additional source files if needed
├─ Inc/ # Project-specific header files
├─ STM32-PWM-Lab.sln # Visual Studio Solution
└─ README.md
