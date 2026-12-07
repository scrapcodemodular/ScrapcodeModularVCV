# ORAND - Passive Logic Gates

ORAND combines two OR gates and two AND gates in a passive logic module. It is designed primarily for trigger and gate signals, though other CV or audio sources can produce different results. As with passive diode logic, signal levels can drop through the circuit. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-orand)

ORAND is a VCV Rack port of the real ORAND hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
See the manufacturer's [manuals and DIY instructions](https://www.scrapcode.co.uk/manuals-and-diy-instructions) for hardware documentation.

## Logic and normaling

An OR output follows its highest positive input, with an approximate 0.6 V diode drop. An AND output requires both inputs to be positive and models two diode drops. These are simple signal-path approximations; they do not model circuit loading. Because the hardware is passive, voltage loss may prevent particularly sensitive inputs from registering a signal.

Normalled connections are:

- OR output 1 to OR input 6.
- Each OR output to the first input of its corresponding AND gate.
- AND output 1 to the second input of AND gate 2 (input 10).

Patching a normalled input replaces that connection. ORAND is monophonic: each input uses only its first channel, and all outputs are mono.

## Faceplates

Choose **Default**, **Classic**, or **Blackout** from the module's right-click menu. Default follows Rack's **View > Choose dark panels if available** preference; Classic and Blackout explicitly select their respective artwork. **Apply to all Scrapcode modules** is enabled by default, so a faceplate choice applies to every Scrapcode module in the patch; turn it off for per-module choices.

The faceplate artwork supplies the visible jacks; transparent Rack patch points are aligned over them.

Build, test, and install ORAND with the other modules from the [combined plugin root](../README.md).
