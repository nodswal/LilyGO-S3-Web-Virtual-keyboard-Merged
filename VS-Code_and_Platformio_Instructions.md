This project is already set up perfectly for PlatformIO in VS Code, which is the easiest way to work with LilyGo boards.

Step-by-step guide for you:

1. Install PlatformIO in VS Code (if you haven't already)

Open VS Code.
Click on the Extensions icon (square blocks) on the left sidebar.
Search for "PlatformIO IDE" (official one by PlatformIO).
Click Install and wait for it to finish (it downloads quite a lot the first time).


2. Download the project

Go to: https://github.com/nodswal/lilyGO-S3-Web-Virtual-Keyboard or https://github.com/DotaPie/Web-Virtual-Keyboard if you want the original (which connects to an existing WI-FI network, it does not create its own)
Click the green Code button → Download ZIP.
Extract the ZIP file somewhere convenient.

Inside the extracted folder you will see a subfolder called Web-Virtual-Keyboard-platformio.
This is the actual PlatformIO project.
3. Open the project in VS Code, if you opened the correct folder it will download components and give you a menu based on the project.

In VS Code, go to File → Open Folder and select the Web-Virtual-Keyboard-platformio folder.

You should now see the PlatformIO sidebar on the left (alien head icon in the side bar where you see Extensions and Explorer).


4. Edit config.h (use explorer to browse the files)

Open the file include/config.h.
Change these lines:

#define MASTER_USER      "admin"            // username for the web login
#define MASTER_PASS      "password"         // password for the web login

#define WIFI_SSID        "VirtualKeyboard"  // name of the Wi-Fi network the board creates
#define WIFI_PASS        "12345678"         // its password (at least 8 characters)

#define SHOW_CREDENTIALS_ON_LCD  true       // show Wi-Fi password and web login on the screen

Tip: Keep these about 16 characters or less so they fit on the small screen. Set SHOW_CREDENTIALS_ON_LCD to false if you don't want them displayed.

If you're not using the exact LILYGO T-Dongle S3, you may also need to change the board in platformio.ini.


5. Build & Upload

Click the PlatformIO icon on the left (click the alien head in the side bar).
Under Project Tasks → your environment (probably lilygo_t_dongle_s3 or similar) → click Build.
If it builds without errors, click Upload.
First time it can take a few minutes (downloads ESP32 tools).


Tip: Put the board in bootloader mode if upload fails:

Hold the BOOT button while plugging in USB, then release it after a few seconds, the screen will be back light but blank.  This does require a firm press of the button to put it into programming mode.


6. Test it

After flashing, plug the native USB (the one on the dongle) into the target computer where you want the virtual keyboard.
The device creates its own Wi-Fi network. The small display shows the network name, Wi-Fi password, web address, and web login.
On your phone or laptop, join that network (on Android, choose to stay connected even though it has no internet), then open a browser and go to http://192.168.4.1

You should see the login page.

Common issues & fixes

Upload fails → Hold BOOT button while plugging USB.
Screen shows "AP failed" → Check that WIFI_PASS is 8-63 characters. For logs, connect a USB-to-UART adapter to the pins and open serial monitor (in PlatformIO: Monitor task) to see logs.
Board not recognized → Check platformio.ini and make sure the board is set correctly.
