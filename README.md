The idea is next:
I doubleclick .gcode file after exporting from slicer, my 3Dprinter(ender3) turning on with relay, file being send to it over wifi, printing being started, after finishing relay turning printer off, all without me touching or even watching.

Folder "python code" contains a terminal program, that should be set as default for .gcode files
Folder "platformio code" contains code for esp32-c3, that controls relay

Wifi and ip parameters for relay should be edited in code directly. Ip's and time coefficent(how longer wait then said in gcode file(mostly printing takes longer)) are in .txt files in same folder as executable file
