# WONK - Quad Envelope Generator

WONK is a four-lane envelope generator with shared Attack and Release controls. Its Wonk control offsets lane times in opposite directions: increasing it lengthens the upper envelopes while shortening the lower ones, and decreasing it reverses that relationship. The hardware offers Attack-Release, Hold-Release, and Loop modes. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-wonk)

WONK is a VCV Rack port of the real WONK hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
For the hardware control overview, see the [WONK Quickstart Guide (PDF)](https://www.scrapcode.co.uk/_files/ugd/a0d7ec_f0b3c26b58644b918fc8139a05ab2d91.pdf).

## Controls

- **Mode:** A, R, or A+R chooses which envelope stage(s) the Wonk control affects.
- **EG Type:** A-R trigger, H-R (hold-release), or Loop.
- **Attack / Release:** set the base times. In H-R mode, Attack sets the hold duration and its tooltip reads **Hold**. Times follow a blended linear/exponential curve.
- **Wonk:** offsets the four lanes by complementary ratios around the center position.
- **CV:** Wonk, Attack, and Release each have a CV input. Monophonic -5 V to +5 V CV offsets its knob across the parameter range, with values clamped at the endpoints.

## Connections and settings

Each of the four trigger/gate inputs controls its own envelope and is monophonic. Unpatched inputs after the first inherit the signal from the input above; an unpatched first input is low. Outputs are 0-10 V envelopes, and the LEDs show their levels.

The right-click menu provides three hardware-jumper settings, all off by default:

- **Gate Mode (AR only):** makes A-R operation respond to gate level.
- **Fast Loop:** changes the Loop time range to 1-20 ms.
- **Long Release:** extends the Release range to 100 ms-8 s.

Without these options, Loop ranges from 20 ms to 4 s and Release from 20 ms to 1.2 s. The H-R attack/hold range is 2 ms to 1.2 s; its attack stage is fixed at 10 ms.

WONK's LED brightness updates are limited to 60 Hz; envelope processing and Rack's global rendering frame rate are unchanged.

The physical module is 8 HP and 44 mm deep, with a listed draw of 18 mA at +12 V, 4 mA at -12 V, and 18 mA at +5 V. These are hardware specifications, not VCV Rack requirements.

## Faceplates

Choose **Default**, **Classic**, or **Blackout** from the module's right-click menu. Default follows Rack's **View > Choose dark panels if available** preference; Classic and Blackout explicitly select their respective artwork. **Apply to all Scrapcode modules** is enabled by default, so a faceplate choice applies to every Scrapcode module in the patch; turn it off for per-module choices.

Build, test, and install WONK with the other modules from the [combined plugin root](../README.md).
