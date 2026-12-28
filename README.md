



https://github.com/user-attachments/assets/24d9658a-9e10-42f2-909c-e917536b91c9




full vid: https://youtu.be/QE03zxChk28?si=hgkhkebr0aCyieeM



<h2>The idea is next:</h2>
I doubleclick .gcode file after exporting it from slicer, my 3Dprinter(ender3) turning on with relay, file being send to it over wifi, printing being started, after finishing relay turning printer off, all without me touching or even watching.

<h3>python code</h3>
This folder contains a terminal program, that should be set as default for .gcode files.<br>
Also there is a bash and batch scripts for compiling executable as --one-file.<br>
"_install" folder contains bash and batch for instaling "requests" library and pyinstaller, in case if you don't have it.

<h3>platformio code</h3>
This folder contains code for esp32-c3, that controls relay.

<h3>dot-local</h3> is a folder with configs for kde, if client being used on linux. Should be placed in "~/.local"<br>
Change Exec and Icon lines according to where you placed 'em.
<br><br>
Wifi and IP parameters for relay should be edited in code directly.<br>Ip's and time coefficent(how longer wait then said in gcode file(mostly printing takes longer)) are in .txt files in same folder as executable file.
<br><br>
File being sent under name A.gcode and deleting previous one each time.<br>
Obviously printer must have an sd card in it.
<h2>Release .zip</h2>
contains both .exe and linux executable for amd64 linux compiled on debian.
