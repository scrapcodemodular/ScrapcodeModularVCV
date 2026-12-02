#include "axiom_dsp.hpp"

#include <cassert>

static void checkPattern(int steps, int hits, int offset) {
	axiom::Lane lane;
	lane.configure({steps, hits, offset});

	int actualHits = 0;
	for (int step = 0; step < steps; ++step) {
		actualHits += lane.pattern[step] ? 1 : 0;
	}
	assert(actualHits == hits);
}

int main() {
	for (int steps = 1; steps <= axiom::kMaxSteps; ++steps) {
		for (int hits = 0; hits <= steps; ++hits) {
			for (int offset = 0; offset <= steps; ++offset) {
				checkPattern(steps, hits, offset);
			}
		}
	}

	axiom::Lane even;
	even.configure({8, 4, 0});
	assert(even.pattern[0]);
	assert(!even.pattern[1]);
	assert(even.pattern[2]);
	assert(!even.pattern[3]);

	axiom::Lane sequence;
	sequence.configure({4, 2, 0});
	assert(sequence.advance());
	assert(!sequence.advance());
	assert(sequence.advance());
	assert(!sequence.advance());
	assert(sequence.position == 0);
	sequence.reset();
	assert(sequence.position == 0);
	assert(sequence.lastStep == -1);

	assert(axiom::mapSteps(0.f) == 1);
	assert(axiom::mapSteps(1.f) == 16);
	assert(axiom::mapCount(0.f, 16) == 0);
	assert(axiom::mapCount(1.f, 16) == 16);
	assert(axiom::controlValue({0.5f, 5.f, true}) == 1.f);
	assert(axiom::controlValue({0.5f, -5.f, true}) == 0.f);
	assert(axiom::controlValue({0.5f, 5.f, false}) == 0.5f);

	axiom::Control hits[axiom::kLaneCount] = {
		{0.f, 0.f, false}, {0.f, 0.f, false},
		{0.f, 0.f, false}, {0.f, 0.f, false}
	};
	axiom::Control secondary[axiom::kLaneCount] = {
		{0.5f, 0.f, false}, {0.25f, 0.f, false},
		{0.5f, 0.f, false}, {0.75f, 0.f, false}
	};

	axiom::LaneSettings splitLane1 =
		axiom::settingsForLane(axiom::Mode::SPLIT, 1, hits, secondary);
	assert(splitLane1.steps == axiom::mapSteps(0.5f));
	assert(splitLane1.offset == axiom::mapCount(0.25f, splitLane1.steps));

	axiom::LaneSettings offsetLane0 =
		axiom::settingsForLane(axiom::Mode::OFFSET, 0, hits, secondary);
	assert(offsetLane0.steps == 16);
	assert(offsetLane0.offset == axiom::mapCount(0.5f, 16));

	axiom::LaneSettings stepsLane2 =
		axiom::settingsForLane(axiom::Mode::STEPS, 2, hits, secondary);
	assert(stepsLane2.steps == axiom::mapSteps(0.5f));
	assert(stepsLane2.offset == 0);

	return 0;
}
