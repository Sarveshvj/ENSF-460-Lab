# ENSF 460 Project 2 - Group 23

## UART and Python

This Python program receives ADC readings and LED intensity from the PIC24 microcontroller through UART.

The program records data for 60 seconds, saves the data into a CSV file, and displays two graphs.

## Requirements

- Python 3
- PySerial
- Matplotlib
- PIC24 microcontroller
- USB serial connection

Install the required libraries using:

`python -m pip install pyserial matplotlib`

## UART Settings

- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1

## How to Run

1. Connect the PIC24 microcontroller to the computer.
2. Check the COM port number.
3. Close RealTerm if it is running.
4. Open a terminal in the folder containing receiver.py.
5. Run the program using `python receiver.py`.
6. Enter the COM port ex.COM3.
7. Click PB1 to turn on the system.
8. Click PB3 to start sending data.
9. Adjust the potentiometer to change the LED intensity.
10. Click PB2 to turn blinking on or off.
11. After 60 seconds, the CSV file will be saved and two graphs will be displayed.

### Note
The recording starts when the first valid data is received.

Click PB3 again or click PB1 to leave ON MODE and stop UART transmission.

## Data Format

The microcontroller sends two numbers separated by a comma.

Example: 535,65

The first number is the ADC reading with in range 0-1023.

The second number is the LED intensity with in range 0-100%.

Each set of data ends with a newline character. Invalid or incomplete data will be ignored.

## Output

The program automatically saves the received data in Group23.csv with the following columns:

- Index
- Time(s)
- Intensity(%)
- ADC

The program also displays two graphs:

- LED Intensity vs Time
- ADC Reading vs Time

Each time running the program will overwrite the old CSV file.
