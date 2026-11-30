# Mouse Nudge

A small, portable Windows utility that nudges the mouse and asks Windows to keep the system and display awake while it runs.

Open `MouseNudge.exe` and click **Start**. Every 2 seconds, Mouse Nudge checks the pointer and, if its position has not changed since the previous check, sends a diagonal nudge of (+5, +5) or (-5, -5), alternating directions. Windows pointer settings and screen edges can affect the actual distance moved. **Stop** or closing the window stops the nudges and releases the power request. Mouse Nudge starts off and saves no settings.

The power request prevents idle sleep and display timeout where Windows honors it. It does not override explicit sleep or guarantee that Windows or another app will stay unlocked.

[Download the latest Mouse Nudge release](https://github.com/jon32446/mouse-nudge/releases/latest).
