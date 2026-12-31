to run virtual 
pio run -e esp32dev -t clean
make run ENV=esp32dev
make run ENV=esp32dev WIFI_FW_AP_PASSWORD=your_password
make run ENV=esp32s3
make run ENV=seeed-xiao-esp32-c5

http://localhost:8080

might want to look into 
https://github.com/davidmonterocrespo24/velxio

need local pio to upload fs 
python3 -m venv ~/.platformio-venv
source ~/.platformio-venv/bin/activate
pip install -U pip
pip install -U platformio



pio run -t uploadfs


 sh ./web/build_emscripten.sh && pio run -t uploadfs



 TODO 
 -find way to prevent vscode from searching in lib and data etc files 
 -speed up emscripten building and normal vs code build 
 -prevent formatting in emscripten_ui file
 -encorperate ui building and upload into main upload function and ensure it does not run unless something changed (make file?)
 - find way to combine transmitter and controller in one repo and have shared lv display files
 - find way for pio to upload to a board based on serial # to avoid confusion? 
 - get map display into lv display
 - reduce clutter and refactor 
 - add automatic navigation features and scanning to track function (includes going to stations line occupied and navigation through switches)
 - have registration and tag writing function built into lv display 
 - make website display nicer and less lag
 - write up build instructions 
 - see if you can install and build this on other platforms mac linux and windows 
 - add automation that builds for few different board types? 
 - add serial output to lv display 
 - change speed control buttons to slider
 - clean up emerscript build script so that we can have display code elsewhere?
 
 - write about how to configure serial port  ls /dev/serial/by-id/
 - need to integrate the sendjson for transmitter working so it can work with new display setup (and receive part too)