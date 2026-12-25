# Budget Gauge Journal (English translation)

> English translation of the original Romanian journal, [jurnal.md](jurnal.md), which I wrote while building the project. Translated with the help of an AI tool and checked by me. If the two versions differ, the Romanian original is the reference.

## Decision: Development environment

- I chose the PlatformIO extension because of the convenience of a widely used platform
- Other options would be Arduino IDE and ESP-IDF, but I haven't tried them personally, so I decided to stay with PlatformIO in VS Code.

## Problem: Missing driver

- When I connected the ESP32 board, Device Manager showed the CP2102 chip, but the laptop had no driver for it (https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- The CP2102 handles the communication between the laptop (USB) and the board (UART)

## Decision: Journal format

- For the journal I chose a Markdown file because it makes it easy to quickly write down a new idea in the same work environment, and easy to put on GitHub

## Problem: Upload speed

- On the first test of the GPIO 2 LED, VS Code gave me an error ("ERROR: A fatal error occurred: Failed to start stub flasher. There was no response.")
- The probable cause is the upload speed, but I don't know whether it comes from the cable or from the CP2102 chip
- The fix is to set an `upload_speed` in `platformio.ini` to lower the transfer speed, because part of the setup doesn't handle the default speed
- This is how I learned about baud rate: the number of bits per second that the board and the laptop have agreed to use, which lets us choose the speed at which information is transmitted

## Microammeter

- I used 3 resistors in series to control the current and not exceed 100 µA, the maximum the meter can show. Without them, the only resistance would have been the coil, the current would have been far above 100 µA and could have burned the coil
- Besides the 3 resistors, I also used a trimmer to adjust the resistance. I set it to maximum first, to avoid any catastrophic failure (fail-safe)
- Problems: while adjusting the trimmer, I realized I had connected the fixed resistors to the trimmer's outer pins, so turning it didn't change the value; I had to use the middle pin instead of an outer one. My breadboard is too small for the ESP32, so I used an extra row of wires to connect it. The microammeter I chose has threaded terminals, which I didn't realize when buying it, so I twisted ordinary wires around the terminals to get the same result

## Measurements

- DAC GPIO 25 (at 255): 3.23 V
- Resistors: 9.95 kΩ + 9.96 kΩ + 5.01 kΩ + 10.57 kΩ (trimmer at maximum, before calibration) = 35.5 kΩ
- Calculated current: 91 µA (without the coil resistance). The meter showed 88 µA before calibration
- After adjusting the trimmer: 100 µA
- Final trimmer setting: 5.99 kΩ
- The meter's accuracy is ±2.5 µA (class 2.5, printed on the dial)
- Meter coil resistance, estimated indirectly: 1.2-1.4 kΩ

## Linearity test

- I tested the circuit at 0%, 25%, 50%, 75% and 100% of the meter's range to check its accuracy
- Readings: 0% -> 0 µA, 25% -> 23 µA, 50% -> 48.5 µA, 75% -> 75 µA, 100% -> 100 µA
- At first I used an integer division (25/100); realizing I needed fractional numbers, I changed it to "25. / 100"
- Conclusion: one DAC step = 0.39 µA, and the accuracy is limited by the meter (±2.5 µA)

## Problem: Overflow

- What I saw: I tested the circuit with different values (for example 150, -10) and noticed that for 150 the meter (which should have been at maximum) went to about 49 µA.

- Cause: the input number goes through the formula (number / 100) \* 255 (dividing by 100 for the percentage and 255 for the values the DAC accepts), and if the result doesn't fit in 8 bits, or if it is negative, only the 8 least significant bits are sent. This is how my board behaved, but the C++ standard doesn't guarantee this result (undefined behavior)

- How I found it: I calculated the result of the formula and noticed that the number is above the 255 limit, which means the value sent is forcibly reduced to 8 bits

- Fix: I added an input filter, so numbers outside the [0, 100] range show an error and are not passed on

- What I learned: every possible kind of input has to be considered before passing data on

## Decision: Where the budget is calculated

- What I chose: the ESP32 keeps the budget and the remaining amount, subtracts payments and saves everything in flash. After testing, I will move the calculation off the board (backend), and the board will then only receive the finished percentage. This switch will happen when the ESP32 prototype reaches its limits: I want to see how annoying it is that I can't see where the money goes, only the percentage going down, and to notice the need for new features such as reports based on the amounts
- Alternatives: doing the calculations only on the ESP32, without a backend, or building the backend from the start so that only the percentage is sent to the board
- Why: I want to build a prototype to test as quickly as possible (fail fast) and see what works, what doesn't and what needs to change
- What I lose: time, since with my choice I will build one thing twice; but it lets me start testing the project much sooner and see how well I get along with this version and what needs to change otherwise

## Decision: Amount format

- What I chose: a valid input is a whole number or a decimal number with a single separator: `.` or `,`
- Alternatives: allowing whole numbers only (but most transactions have decimals)
- Why: I chose a format that rejects any typing mistake with characters other than the ones I use, though it doesn't stop me from entering a wrong number
- What I lose: I can still enter the wrong number (e.g. `455,0` instead of `45,50`)

## Decision: Entering the amounts

- What I chose: I enter the amounts manually, in the evening, from my phone
- Alternatives: automating it with bank statements
- Why: I chose the option that is easiest to implement for version 1 of the project
- What I lose: I might forget to enter some transactions

## Decision: Repository structure (monorepo)

- What I chose: a single repo, with the `docs` and `firmware` folders
- Alternatives: one repo for each part (firmware and backend)
- Why: I also want to build a backend, and a change that affects both the firmware and the backend can be made in a single commit. It also makes the whole project much easier to see
- What I lose: I can't have separate visibility for the backend

## Decision: Representing amounts in memory

- What I chose: I store all amounts as an integer number of bani (e.g. 45,50 = 4550)
- Alternatives: storing them as decimal numbers (double)
- Why: double operations lose precision. Very little, admittedly, but it adds up with every transaction
- What I lose: I have to write my own number conversion functions

## Decision: Fixed monthly budget, independent of income

- What I chose: I set the budget myself, at the beginning of the month
- Alternatives: the budget grows with every income
- Why: I want to decide exactly how much I spend, so that I can also save every month
- What I lose: the device doesn't know the ratio between what I spend and what I earn

## Decision: Phone to ESP32 communication over the local network

- What I chose: using the same Wi-Fi network to communicate with the board
- Alternatives: a server on the internet (backend) / the board creating its own Wi-Fi network
- Why: I don't need a backend to have something that works
- What I lose: I can only communicate with it while I'm on the same Wi-Fi

## Decision: Handling budget overruns

- What I chose: the payment is accepted, the needle stays at 0 and the remaining amount becomes negative
- Alternatives: stopping it at 0 / rejecting the payment
- Why: with this option I can find out by how much I went over
- What I lose: visibility, since on the needle I can't tell a finished budget from an exceeded one

## Problem: Corrupted characters in the Serial Monitor

- What I saw: sometimes, at the start of a reply from the board, strange characters replace the first letters, exactly 64 characters
- Cause: unknown
- What I found out: 64 bytes is the maximum size of a USB packet, so I suspect the path: cable - port - CP2102. The upload failed twice and worked when I retried, on the same port, so the problem is intermittent.
- Fix: when it happens again, I'll change the cable first, then the port

## Problem: Data lost when disconnected

- What I saw: after unplugging the cable, the remaining amount went back to its initial value in the code, which was the full budget of 1000 lei.
- Cause: the variables are kept in RAM, which is cleared
- How I found it: I ran a test: after a 45,50 transaction, I unplugged the cable, plugged it back in and added another transaction of 100. The needle went to 90 instead of ~85, so the board had started again from the full budget of 1000 lei.
- Fix: `Preferences`, saving the values in flash

## Decision: Setting the budget starts a new month

- What I chose: every time the budget is set, it counts as the start of a new month, so the remaining budget is also reset to the new budget
- Alternatives: the remaining amount (or the overrun) is added to the new budget
- Why: it's simpler to follow. If I overspend, I don't want the difference to be taken automatically from next month's budget, because that could confuse me if I'm not paying attention
- What I lose: changing the budget in the middle of the month erases what I have already spent

## Decision: The board's address on the phone

- What I chose: a fixed name, `budget.local`, on the laptop, for quick and convenient use. On the phone I still need the IP address for now
- Alternatives: a reservation in the router / a fixed IP set in the code
- Why: for now it gives the best balance between the time it takes and what I get
- What I lose: on the phone I have to look up the new IP in the serial monitor every time it changes
