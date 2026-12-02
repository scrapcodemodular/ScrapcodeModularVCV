#pragma once

#include <algorithm>

namespace axiom {

constexpr int kLaneCount = 4;
constexpr int kMaxSteps = 16;

enum class Mode {
	STEPS,
	SPLIT,
	OFFSET
};

inline float clampControl(float value) {
	return std::max(0.f, std::min(value, 1.f));
}

struct Control {
	float knob;
	float cv;
	bool connected;

	Control(float knob = 0.f, float cv = 0.f, bool connected = false)
		: knob(knob), cv(cv), connected(connected) {
	}
};

inline float controlValue(const Control& control) {
	const float cvOffset = control.connected
		? std::max(-5.f, std::min(control.cv, 5.f)) / 10.f
		: 0.f;
	return clampControl(control.knob + cvOffset);
}

inline int mapSteps(float control) {
	return std::max(1, std::min(static_cast<int>(clampControl(control) * kMaxSteps) + 1,
		kMaxSteps));
}

inline int mapCount(float control, int steps) {
	const int maximum = std::max(1, std::min(steps, kMaxSteps));
	return std::max(0, std::min(static_cast<int>(clampControl(control) * (maximum + 1)),
		maximum));
}

struct LaneSettings {
	int steps;
	int hits;
	int offset;

	LaneSettings(int steps = kMaxSteps, int hits = 1, int offset = 0)
		: steps(steps), hits(hits), offset(offset) {
	}
};

inline LaneSettings settingsForLane(Mode mode, int lane,
		const Control (&hitControls)[kLaneCount],
		const Control (&secondaryControls)[kLaneCount]) {
	lane = std::max(0, std::min(lane, kLaneCount - 1));
	LaneSettings settings;

	switch (mode) {
		case Mode::STEPS:
			settings.steps = mapSteps(controlValue(secondaryControls[lane]));
			settings.offset = 0;
			break;
		case Mode::SPLIT:
			settings.steps = mapSteps(controlValue(secondaryControls[0]));
			settings.offset = lane == 0 ? 0
				: mapCount(controlValue(secondaryControls[lane]), settings.steps);
			break;
		case Mode::OFFSET:
			settings.steps = kMaxSteps;
			settings.offset = mapCount(controlValue(secondaryControls[lane]), settings.steps);
			break;
	}

	settings.hits = mapCount(controlValue(hitControls[lane]), settings.steps);
	return settings;
}

struct Lane {
	int steps = kMaxSteps;
	int hits = 1;
	int offset = 0;
	int position = 0;
	int lastStep = -1;
	bool pattern[kMaxSteps] = {};

	Lane() {
		rebuildPattern();
	}

	void configure(const LaneSettings& settings) {
		const int newSteps = std::max(1, std::min(settings.steps, kMaxSteps));
		const int newHits = std::max(0, std::min(settings.hits, newSteps));
		const int newOffset = std::max(0, std::min(settings.offset, newSteps));
		if (steps == newSteps && hits == newHits && offset == newOffset) {
			return;
		}

		steps = newSteps;
		hits = newHits;
		offset = newOffset;
		rebuildPattern();
	}

	int currentStep() const {
		return std::max(0, std::min(position, steps - 1));
	}

	bool advance() {
		const int step = currentStep();
		const bool hit = pattern[step];
		lastStep = step;
		position = (step + 1) % steps;
		return hit;
	}

	void reset() {
		position = 0;
		lastStep = -1;
	}

private:
	void rebuildPattern() {
		for (int step = 0; step < kMaxSteps; ++step) {
			pattern[step] = false;
		}

		for (int logicStep = 1; logicStep <= steps; ++logicStep) {
			const int remainder = ((logicStep + offset) * hits) % steps;
			const int positionInPattern = steps - logicStep;
			pattern[positionInPattern] = remainder < hits;
		}
	}
};

} // namespace axiom
