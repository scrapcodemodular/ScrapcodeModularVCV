# X - Compact Passive Multiple

X is a passive four-section multiple with four inputs and twelve outputs. Each section fans its signal out to three outputs, and the normalled inputs can combine sections into common layouts such as one 1x12, two 1x6 splits, four 1x3 splits, or a mixed arrangement. The physical module draws no power. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-x)

X is a VCV Rack port of the real X hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
For the hardware control overview, see the [X Quickstart Guide (PDF)](https://www.scrapcode.co.uk/_files/ugd/a0d7ec_3f53c2ca6fc04dd7a9adf641251575e4.pdf).

## Signal routing

The four inputs are normalled in a ring following the faceplate arrows: upper-left, upper-right, lower-right, lower-left, then back to upper-left. An unpatched input carries the preceding section's signal; patching an input starts a new signal group. With no inputs connected, the outputs are silent.

This allows common split layouts such as one 1x12, two 1x6, four 1x3, or one 1x6 plus two 1x3.

X is monophonic. Each input uses only its first channel, and all outputs are mono.

## Faceplates

Choose **Default**, **Classic**, or **Blackout** from the module's right-click menu. Default follows Rack's **View > Choose dark panels if available** preference; Classic and Blackout explicitly select their respective artwork. **Apply to all Scrapcode modules** is enabled by default, so a faceplate choice applies to every Scrapcode module in the patch; turn it off for per-module choices.

The faceplate artwork supplies the visible jacks; transparent Rack patch points are aligned over them.

The physical module is 4 HP and 13 mm deep. These are hardware specifications, not VCV Rack requirements.

Build, test, and install X with the other modules from the [combined plugin root](../README.md).
