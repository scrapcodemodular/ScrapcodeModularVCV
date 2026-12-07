# QUATT - Multenuverter

QUATT combines four attenuverters with a buffered multiple: each channel can reduce or invert its signal, while buffering lets a source feed multiple outputs without the passive level loss of a simple split. The first input is normalled to +10 V, so the module can also provide a static voltage. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-quatt)

QUATT is a VCV Rack port of the real QUATT hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
For the hardware control overview, see the [QUATT Quickstart Guide (PDF)](https://www.scrapcode.co.uk/_files/ugd/a0d7ec_23d84aab7c8a4db6987c024873408fee.pdf).

## Controls and signal flow

Each knob ranges from -100% to +100%: counter-clockwise inverts the signal, the midpoint is silent, and clockwise passes it at full level. The tooltip shows the amount as a whole-number percentage.

Inputs are normalled from top to bottom. An unpatched input receives the preceding input's signal; an unpatched first input receives 10 V. Each output carries its channel's input multiplied by that channel's attenuverter setting.

QUATT is monophonic. Each input uses only its first channel, and all outputs are mono.

## Faceplates

Choose **Default**, **Classic**, or **Blackout** from the module's right-click menu. Default follows Rack's **View > Choose dark panels if available** preference; Classic and Blackout explicitly select their respective artwork. **Apply to all Scrapcode modules** is enabled by default, so a faceplate choice applies to every Scrapcode module in the patch; turn it off for per-module choices.

The visible jack artwork is paired with active Rack patch points. QUATT's knobs use AXIOM's small-knob graphic.

The physical module is 6 HP and 30 mm deep, with a listed draw of 22 mA at +12 V, 10 mA at -12 V, and 0 mA at +5 V. These are hardware specifications, not VCV Rack requirements.

Build, test, and install QUATT with the other modules from the [combined plugin root](../README.md).
