<iframe width="560" height="315" src="https://www.youtube.com/embed/QE03zxChk28?si=V21MkWt7lBP-Cic1" title="YouTube video player" frameborder="0" allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture; web-share" referrerpolicy="strict-origin-when-cross-origin" allowfullscreen></iframe>


<h2>The idea is next:</h2>
I doubleclick .gcode file after exporting it from slicer, my 3Dprinter(ender3) turning on with relay, file being send to it over wifi, printing being started, after finishing relay turning printer off, all without me touching or even watching.

<h3>python code</h3>
This folder contains a terminal program, that should be set as default for .gcode files.<br>
Also there is a bash and batch scripts for compiling executable as --one-file.<br>
"_install" folder concains bash and batch for instaling "requests" library and pyinstaller, in case if you don't have it.

<h3>platformio code</h3>
This folder contains code for esp32-c3, that controls relay.

<h3>dot-local</h3> is a folder with configs for kde, is client being used on linux. Should be placed in "~/.local"
<br><br>
Wifi and IP parameters for relay should be edited in code directly.<br>Ip's and time coefficent(how longer wait then said in gcode file(mostly printing takes longer)) are in .txt files in same folder as executable file.
<h2>Release .zip</h2>
contains both .exe and linux executable for amd64 linux compiled on debian.
