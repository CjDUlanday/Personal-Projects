# Arduino Medicine Organizer and Reminder System

A six-compartment medicine organizer designed to provide scheduled medication reminders and monitor compartment access using an Arduino-based system.

## Overview

An Arduino-based system using a and a DS3231 Real-Time Clock (RTC) module to manage medication schedules for six individual compartments. Each compartment has a dedicated LED indicator and a magnetic reed switch to detect when it is opened.
When a scheduled reminder is triggered, the corresponding LED lights up and the buzzer produces an alert. The system monitors the compartments and checks whether the user opens the correct one. Opening the wrong compartment activates a warning tone, while opening the assigned compartment clears the reminder.

## Features

- Six independently scheduled medicine compartments
- Real-time clock scheduling using the DS3231 RTC module
- Individual LED indicators for each compartment
- Magnetic reed switches for detecting compartment openings
- Buzzer notifications for scheduled reminders
- Warning tone when an incorrect compartment is opened
- Automatic reminder shutdown after 60 seconds
- Serial Monitor output for clock readings, reminders, and system status

## Hardware Components

- Arduino Board
- DS3231 Real-Time Clock (RTC) Module
- 6 Magnetic Reed Switches
- 6 LEDs
- Buzzer
- Medicine Organizer with Six Compartments
- Jumper Wires

## Software and Libraries

- Arduino IDE
- Wire Library
- RTClib


## How It Works

1. The Arduino initializes the six compartment indicators, reed switches, buzzer, and RTC module.
2. The DS3231 RTC provides the current time for checking the scheduled reminders.
3. When a compartment's assigned reminder time is reached, its LED turns on and the buzzer produces two short beeps.
4. The system monitors all six compartments through their reed switches.
5. If the correct compartment is opened, the reminder stops and the system returns to standby.
6. If an incorrect compartment is opened while a reminder is active, the buzzer produces a continuous warning tone.
7. If the correct compartment is not opened within 60 seconds, the reminder automatically shuts down.
8. The system continues checking the schedule for the next reminder.

## Project Configuration

Each compartment has its own assigned hour and minute, allowing individual reminder schedules to be configured directly in the Arduino code.

The `enabled` setting also allows individual compartments to be activated or disabled.

## Project Files

- `src/` - Arduino source code
- `images/` - Project photos, hardware setup, and demonstrations
- `README.md` - Project documentation

## Project Status

Completed prototype.

## Author

Christian Jay D. Ulanday

Computer Engineering Student  
Laguna State Polytechnic University
