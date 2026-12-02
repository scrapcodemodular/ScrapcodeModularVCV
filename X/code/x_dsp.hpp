#pragma once

namespace xmult {

constexpr int kInputCount = 4;
constexpr int kOutputsPerInput = 3;

template <typename T>
inline void normalizeRing(T values[kInputCount],
		const bool connected[kInputCount], T noInputsValue) {
	int firstConnected = -1;
	for (int input = 0; input < kInputCount; ++input) {
		if (connected[input]) {
			firstConnected = input;
			break;
		}
	}

	if (firstConnected < 0) {
		for (int input = 0; input < kInputCount; ++input) {
			values[input] = noInputsValue;
		}
		return;
	}

	int previous = firstConnected;
	for (int offset = 1; offset < kInputCount; ++offset) {
		const int input = (firstConnected + offset) % kInputCount;
		if (!connected[input]) {
			values[input] = values[previous];
		}
		previous = input;
	}
}

} // namespace xmult
