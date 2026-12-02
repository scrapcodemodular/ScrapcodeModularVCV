# QUATT - Multenuverter

QUATT combines four attenuverters with a buffered multiple. Each channel scales its input from inverted polarity through silence to full level, while the normalled input chain distributes signals to following channels. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-quatt)

QUATT is a VCV Rack port of the real QUATT hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).

## Controls and signal flow

Each knob ranges from -100% to +100%: counter-clockwise inverts the signal, the midpoint is silent, and clockwise passes it at full level. The tooltip shows the amount as a whole-number percentage.

Inputs are normalled from top to bottom. An unpatched input receives the preceding input's signal; an unpatched first input receives 10 V. Each output carries its channel's input multiplied by that channel's attenuverter setting.

QUATT is monophonic. Each input uses only its first channel, and all outputs are mono.

## Faceplates

Choose **Classic faceplate** or **Blackout faceplate** from the module's right-click menu. Rack's **View > Use dark panels if available** preference selects the Blackout artwork.

The visible jack artwork is paired with active Rack patch points. QUATT's knobs use AXIOM's small-knob graphic.

Build, test, and install QUATT with the other modules from the [combined plugin root](../README.md).
