# AXIOM - Euclidean Rhythm Generator

AXIOM spreads a selected number of hits across four independent rhythmic lanes. Set each lane's cycle length or starting offset to create patterns that shift against one another, and advance them from the internal clock or an external trigger. Using lengths of 13, 14, 15, and 16 steps gives a combined cycle of 21,840 steps. [ModularGrid listing](https://modulargrid.net/e/scrapcode-modular-axiom)

AXIOM is a VCV Rack port of the real AXIOM hardware module, available at [scrapcode.co.uk](https://scrapcode.co.uk).
For the hardware control overview, see the [AXIOM Quickstart Guide (PDF)](https://www.scrapcode.co.uk/_files/ugd/a0d7ec_cc196e451fee4256a309e1a3ca6faea1.pdf).

## Sequencing

The **Hits** control sets the number of triggers in a lane. The secondary control is interpreted by the selected mode:

- **Steps:** each lane sets its own sequence length.
- **Split:** Lane 1 sets the shared length; Lanes 2-4 set their offsets.
- **Offset:** every lane uses 16 steps, and each secondary control sets its offset.

Independent lane lengths let the rhythms move in and out of phase.

The internal clock is adjustable from 20 to 240 BPM. **Link** controls whether its ticks advance the lanes. The **Next Step** input advances them independently of Link, and the **Reset** input returns all lanes to their starting position.

## Connections and display

Each lane has separate Hits CV and secondary-control CV inputs. The CV jacks are monophonic; their -5 V to +5 V signal adds a bipolar offset to the associated knob, clamped at the parameter limits.

The Clock output and four lane outputs produce 6.5 V, 2 ms trigger pulses. Activity LEDs have a 40 ms nominal pulse. The display shows the lane patterns, hit/step/offset values, mode, and tempo. Display and LED brightness updates are limited to 60 Hz; audio processing is not.

Tooltips report the current Hits count over sequence length and the active Steps or Offset value.

## Faceplates

Choose **Classic faceplate** or **Blackout faceplate** from the module's right-click menu. Rack's **View > Use dark panels if available** preference selects the Blackout artwork.

AXIOM's faceplate artwork supplies the visible jack sockets; active Rack patch points are aligned over them.

Build, test, and install AXIOM with the other modules from the [combined plugin root](../README.md).
