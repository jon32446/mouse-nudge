# Mouse Nudge

A small, portable Windows utility that nudges the mouse and asks Windows to keep the system and display awake while it runs.

Open `MouseNudge.exe` and click **Start**. Every 30 seconds, Mouse Nudge checks the pointer and skips the nudge if its position has changed since the previous check. **Stop** or closing the window stops the nudges and releases the power request. Mouse Nudge starts off and saves no settings.

The power request prevents idle sleep and display timeout where Windows honors it. It does not override explicit sleep or guarantee that Windows or another app will stay unlocked.

[Download the latest Mouse Nudge release](https://github.com/jon32446/mouse-nudge/releases/latest).
