# AXIOM - Euclidean Rhythm Generator

AXIOM spreads a selected number of hits across four independent rhythmic lanes. Set each lane's cycle length or starting offset to create patterns that shift against one another, and advance them from the internal clock or an external trigger. Using lengths of 13, 14, 15, and 16 steps gives a combined cycle of 21,840 steps - potentially taking a very very long time to repeat! [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-axiom)

AXIOM is a VCV Rack port of the real AXIOM hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
For the hardware control overview, see the [AXIOM Quickstart Guide (PDF)](https://www.scrapcode.co.uk/_files/ugd/a0d7ec_cc196e451fee4256a309e1a3ca6faea1.pdf).

## Sequencing

The **Hits** control sets the number of triggers in a lane. The secondary control is interpreted by the selected mode:

- **Mode switch — Steps:** each lane's secondary control sets that lane's sequence length.
- **Mode switch — Split:** Lane 1's secondary control sets a shared length; Lanes 2-4 set their offsets within it.
- **Mode switch — Offset:** every lane uses 16 steps, and each secondary control sets that lane's offset.

Independent lane lengths let the rhythms move in and out of phase.

The internal clock is adjustable from 20 to 240 BPM and continues to produce Clock output pulses whether **Link** is Off or On. Turn **Link** On to let internal clock ticks advance all lanes; turn it Off to keep the clock running without advancing the sequences. The **Next Step** input advances the lanes independently of Link, and the **Reset** input returns them to their starting positions.

## Connections and display

Each lane has separate Hits CV and secondary-control CV inputs. The CV jacks are monophonic; their -5 V to +5 V signal adds a bipolar offset to the associated knob, clamped at the parameter limits.

The Clock output and four lane outputs produce 6.5 V, 2 ms trigger pulses. Activity LEDs have a 40 ms nominal pulse. The display shows the lane patterns, hit/step/offset values, mode, and tempo. Display and LED brightness updates are limited to 60 Hz; audio processing is not.

Tooltips report the current Hits count over sequence length and the active Steps or Offset value.

## Faceplates

Choose **Default**, **Classic**, or **Blackout** from the module's right-click menu. Default follows Rack's **View > Choose dark panels if available** preference; Classic and Blackout explicitly select their respective artwork. **Apply to all Scrapcode modules** is enabled by default, so a faceplate choice applies to every Scrapcode module in the patch; turn it off for per-module choices.

AXIOM's faceplate artwork supplies the visible jack sockets; active Rack patch points are aligned over them.

Build, test, and install AXIOM with the other modules from the [combined plugin root](../README.md).
