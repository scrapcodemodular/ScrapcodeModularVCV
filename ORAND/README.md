# ORAND - Passive Logic Gates

ORAND contains two three-input OR gates and two two-input AND gates. They are passive-style logic circuits intended primarily for trigger and gate signals; experimenting with CV or audio can produce other results. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-orand)

ORAND is a VCV Rack port of the real ORAND hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).

## Logic and normaling

An OR output follows its highest positive input, with an approximate 0.6 V diode drop. An AND output requires both inputs to be positive and models two diode drops. These are simple signal-path approximations; they do not model circuit loading. Because the hardware is passive, voltage loss may prevent particularly sensitive inputs from registering a signal.

Normalled connections are:

- OR output 1 to OR input 6.
- Each OR output to the first input of its corresponding AND gate.
- AND output 1 to the second input of AND gate 2 (input 10).

Patching a normalled input replaces that connection. ORAND is monophonic: each input uses only its first channel, and all outputs are mono.

## Faceplates

Choose **Classic faceplate** or **Blackout faceplate** from the module's right-click menu. Rack's **View > Use dark panels if available** preference selects the Blackout artwork.

The faceplate artwork supplies the visible jacks; transparent Rack patch points are aligned over them.

Build, test, and install ORAND with the other modules from the [combined plugin root](../README.md).
