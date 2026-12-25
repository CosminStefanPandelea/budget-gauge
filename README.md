



# Budget Gauge

A desk gadget with an analog needle that shows how much of my monthly budget is left.

https://github.com/user-attachments/assets/f1cbbbcf-6477-417e-9e1f-65a4dc32c7f7

## Why

As a student, I noticed that I was overspending almost every month. After a few months of tracking my expenses, I set a monthly limit using spending pockets in Revolut, but whenever a pocket ran out, I simply paid with another card. That's when I realized the limit wasn't the problem: I just never had a clear sense of how much I had already spent and how much was left. So I built a gadget that keeps that number in front of me all the time, on my desk.

## Features

- Set your monthly budget and add each expense from your phone or laptop browser, over Wi-Fi

- See the monthly budget and the remaining budget

- The analog needle shows the percentage of the budget that is left

- Invalid amounts are rejected with an error; both `45,50` and `45.50` are accepted

- The budget and the remaining amount are saved in flash, so nothing is lost when the power is disconnected

## How it works

```
phone/laptop -Wi-Fi-> ESP32 -DAC-> resistors --> microammeter
```

1. You enter an expense or a new budget on the web page served by the ESP32.
2. The ESP32 checks that the amount is valid, then converts it from text to an integer number in bani (1/100 of a leu), e.g. 45,50 lei -> 4550.
3. The expense is subtracted from the remaining budget, and the result is saved in flash memory.
4. The remaining budget is turned into a value from 0 to 255 (remaining / budget \* 255) and sent to the ESP32's DAC, which outputs a voltage between 0 and about 3.2V.
5. Three resistors and a trimmer potentiometer in series limit the current, so that the maximum voltage gives exactly 100 µA, the full scale of the microammeter.

## Hardware

- ESP32 DOIT DevKit V1
- Microammeter 0-100 µA, class 2.5 (85C1), 64x56 mm
- 2 x 10 kΩ resistor, 1 x 5.1 kΩ resistor
- 10 kΩ multi-turn trimmer
- 830-point breadboard, jumper wires, USB cable

### Wiring

```
GPIO25 -> 10 kΩ -> 10 kΩ -> trimmer -> 5.1 kΩ -> meter(+) -> meter(-) -> GND
```

### Calibration

The meter reaches full scale at 100 µA. With the DAC at 255 (measured 3.23 V), the total resistance must be 3.23 V / 100 µA ≈ 32.3 kΩ. That total also includes the meter coil, whose resistance I could not measure safely, and the resistors have tolerances, so I used a trimmer to adjust it.

1. The trimmer started at its maximum resistance (lowest current, so the meter could not be overloaded): the meter showed 88 µA.
2. I turned it down until a DAC value of 255 read exactly 100 µA.
3. Measured values: fixed resistors 9.95 + 9.96 + 5.01 kΩ = 24.92 kΩ, final trimmer setting 5.99 kΩ

This also gives an indirect estimate of the meter coil resistance: 32.3 - 24.92 - 5.99 ≈ 1.4 kΩ (about 1.2 kΩ from the first reading at 88 µA). The difference is within the meter's ±2.5% accuracy class.

Expected -> real: 25 -> 23 µA, 50 -> 48.5 µA, 75 -> 75 µA, 100 -> 100 µA, all within ±2.5 µA.

## Build & run

1. Wire the parts as shown in [Wiring](#wiring) and connect the ESP32 to your computer with a micro-usb data cable.
2. Install [VS CODE](https://code.visualstudio.com/) with the [PlatformIO](https://platformio.org/) extension. On windows you may also need the [CP210x USB driver](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers).
3. Clone the repository and open the `firmware` folder in VS Code.
4. Copy `include/secrets.example.h` to `include/secrets.h` and fill in your Wi-Fi name and password. `secrets.h` is ignored by Git, so your password is never committed.
5. Upload the firmware and open the serial monitor. After connecting to Wi-Fi, the board prints its IP address.
6. On a phone or laptop on the same Wi-Fi, open that IP address, or `http://budget.local` on devices that support mDNS.

## Design decisions

All the decisions I made and the problems I ran into are documented in my build journal, [docs/jurnal.md](docs/jurnal.md). I wrote it in Romanian while building the project; an English translation, made with the help of AI, is in [docs/journal-en.md](docs/journal-en.md). The Romanian original is the reference.

Among other things, it explains how I chose the format for entering amounts, why amounts are stored as integers in bani (`45,50` -> `4550`), and why the budget is calculated on the ESP32 for now instead of on a backend.

## Roadmap

- [ ] LED bar graph (LM3914) and low-budget warning LED (LM393)
- [ ] A backend, so I can analyze my expenses in more detail
- [ ] Entering transactions from anywhere, not only from the same Wi-Fi network
