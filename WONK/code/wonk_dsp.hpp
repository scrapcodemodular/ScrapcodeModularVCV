#pragma once

#include <algorithm>
#include <cmath>

namespace wonk {

enum class Type {
	AR,
	HR,
	LOOP
};

enum class Mode {
	ATTACK,
	RELEASE,
	BOTH
};

enum class Stage {
	OFF,
	ATTACK,
	HOLD,
	RELEASE
};

inline float mapTime(float position, float minimum, float maximum) {
	const float linearBlend = 0.455f;
	position = std::max(0.f, std::min(position, 1.f));
	const float linearTime = minimum + (maximum - minimum) * position;
	const float exponentialTime = minimum * std::pow(maximum / minimum, position);
	return exponentialTime + (linearTime - exponentialTime) * linearBlend;
}

struct TimeMapCache {
	float get(float position, float minimum, float maximum) {
		if (!valid || position != cachedPosition
				|| minimum != cachedMinimum || maximum != cachedMaximum) {
			cachedPosition = position;
			cachedMinimum = minimum;
			cachedMaximum = maximum;
			cachedValue = mapTime(position, minimum, maximum);
			valid = true;
		}
		return cachedValue;
	}

private:
	bool valid = false;
	float cachedPosition = 0.f;
	float cachedMinimum = 0.f;
	float cachedMaximum = 0.f;
	float cachedValue = 0.f;
};

inline float positionForTime(float time, float minimum, float maximum) {
	if (time <= minimum) {
		return 0.f;
	}
	if (time >= maximum) {
		return 1.f;
	}

	float low = 0.f;
	float high = 1.f;
	for (int i = 0; i < 24; ++i) {
		const float middle = (low + high) * 0.5f;
		if (mapTime(middle, minimum, maximum) < time) {
			low = middle;
		}
		else {
			high = middle;
		}
	}
	return (low + high) * 0.5f;
}

inline float controlValue(float knob, float cv, bool connected) {
	const float cvOffset = connected
		? std::max(-5.f, std::min(cv, 5.f)) / 10.f
		: 0.f;
	return std::max(0.f, std::min(knob + cvOffset, 1.f));
}

inline void normalizeInputChain(float voltages[4], const bool connected[4]) {
	if (!connected[0]) {
		voltages[0] = 0.f;
	}
	for (int channel = 1; channel < 4; ++channel) {
		if (!connected[channel]) {
			voltages[channel] = voltages[channel - 1];
		}
	}
}

inline float wonkMultiplier(float position, float low, float high) {
	const float lowEdge = 500.f / 1023.f;
	const float highEdge = 520.f / 1023.f;
	if (position < lowEdge) {
		return low + (1.f - low) * position / lowEdge;
	}
	if (position > highEdge) {
		return 1.f + (high - 1.f) * (position - highEdge) / (1.f - highEdge);
	}
	return 1.f;
}

struct Envelope {
	Stage stage = Stage::OFF;
	float level = 0.f;
	float triggerElapsed = 0.f;

	void process(float deltaTime, bool risingEdge, bool gateHigh, Type type,
			bool gateMode, float attackTime, float releaseTime,
			float hrAttackTime = 0.01f) {
		deltaTime = std::max(deltaTime, 0.f);
		attackTime = std::max(attackTime, 0.0001f);
		releaseTime = std::max(releaseTime, 0.0001f);

		if (type == Type::LOOP) {
			if (risingEdge) {
				level = 0.f;
				stage = Stage::ATTACK;
				triggerElapsed = 0.f;
			}
			else if (stage == Stage::OFF) {
				stage = Stage::ATTACK;
			}
		}
		else if (risingEdge) {
			stage = Stage::ATTACK;
			triggerElapsed = 0.f;
		}

		if (type == Type::AR && gateMode && !gateHigh
				&& (stage == Stage::ATTACK || stage == Stage::HOLD)) {
			stage = Stage::RELEASE;
		}

		switch (stage) {
			case Stage::OFF:
				level = 0.f;
				break;
			case Stage::ATTACK: {
				const float duration = type == Type::HR ? hrAttackTime : attackTime;
				level = std::min(1.f, level + deltaTime / std::max(duration, 0.0001f));
				triggerElapsed += deltaTime;
				if (level >= 1.f) {
					if (type == Type::AR) {
						stage = gateMode && gateHigh ? Stage::HOLD : Stage::RELEASE;
					}
					else if (type == Type::HR) {
						stage = triggerElapsed >= attackTime ? Stage::RELEASE : Stage::HOLD;
					}
					else {
						stage = Stage::RELEASE;
					}
				}
				break;
			}
			case Stage::HOLD:
				triggerElapsed += deltaTime;
				if (type == Type::HR && triggerElapsed >= attackTime) {
					stage = Stage::RELEASE;
				}
				break;
			case Stage::RELEASE:
				level = std::max(0.f, level - deltaTime / releaseTime);
				if (level <= 0.f) {
					stage = type == Type::LOOP ? Stage::ATTACK : Stage::OFF;
				}
				break;
		}
	}
};

} // namespace wonk
