import requests
import sys
import time
import re
import os

coefficient = ""
ip_printer = ""
ip_relay = ""

gcode = "C:\\Users\\anipalary\\Desktop\\1.gcode"
gcode = sys.argv[1]

timeout = 0

with open(os.path.dirname(sys.argv[0])+"\\coefficient.txt", "r") as file:
    for line in file:
        coefficient = float(line)

with open(os.path.dirname(sys.argv[0])+"\\printer.txt", "r") as file:
    for line in file:
        ip_printer = line

with open(os.path.dirname(sys.argv[0])+"\\relay.txt", "r") as file:
    for line in file:
        ip_relay = line

with open(gcode, "r") as file:
    for line in file:
        res = re.search("^;TIME_ELAPSED:(\\d+)\\.\\d+$", line)
        if(res):
            timeout = int(res.group(1))

print("time needed: %d" % timeout)

print("turning on")
r = requests.get("http://"+ip_relay+"/relay-on")
#print("finished with %d" % r.status_code)

print("\nwaiting 7 seconds for printer to connect\n")
time.sleep(7)

print("\nsending gcode")
r = requests.post("http://"+ip_printer+"/upload", files={'myfile': ("A.GCO", open(gcode,'rb').read())})
#print("finished with %d" % r.status_code)

print("\nstarting printing")
r = requests.get("http://"+ip_printer+"/command_silent?commandText=M23%20/A.GCO%0AM24")
#print("finished with %d" % r.status_code)

r = requests.get("http://"+ip_relay+"/off-timeout?time=%d" % (timeout * coefficient))

isitno = input("\nRelay will turn printer off after %d seconds\nYou can type \"NO\" to cancel turning off\nor just press Enter to close window" % (timeout * coefficient))

if (isitno == "NO"):
    requests.get("http://"+ip_relay+"/relay-on")