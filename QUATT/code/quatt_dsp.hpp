#pragma once

#include <algorithm>

namespace quatt {

constexpr int kInputCount = 4;
constexpr float kDefaultInputVoltage = 10.f;

inline void normalizeInputChain(float voltages[kInputCount],
		const bool connected[kInputCount]) {
	if (!connected[0]) {
		voltages[0] = kDefaultInputVoltage;
	}
	for (int input = 1; input < kInputCount; ++input) {
		if (!connected[input]) {
			voltages[input] = voltages[input - 1];
		}
	}
}

inline float attenuvert(float input, float amount) {
	amount = std::max(-1.f, std::min(amount, 1.f));
	return input * amount;
}

} // namespace quatt
