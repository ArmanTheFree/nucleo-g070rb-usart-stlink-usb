For flashin the board and testing the code the STM32CubeIDE was used

clock is preset to 16MHz. Change when needed.

After flashing the board will send the string "hello world\r\n\0" over using the uart protocol whenever the user button(B1) is pressed

uart is used with the default values: no parity, 8 bits of data, baudRate on the PC should be set to 9600

