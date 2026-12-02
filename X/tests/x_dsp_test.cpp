#include "x_dsp.hpp"

#include <cassert>

int main() {
	float signals[xmult::kInputCount] = {};
	bool connected[xmult::kInputCount] = {};
	xmult::normalizeRing(signals, connected, 0.f);
	for (int input = 0; input < xmult::kInputCount; ++input) {
		assert(signals[input] == 0.f);
	}

	signals[0] = 5.f;
	signals[2] = -3.f;
	connected[0] = true;
	connected[2] = true;
	xmult::normalizeRing(signals, connected, 0.f);
	assert(signals[0] == 5.f);
	assert(signals[1] == 5.f);
	assert(signals[2] == -3.f);
	assert(signals[3] == -3.f);

	for (int input = 0; input < xmult::kInputCount; ++input) {
		connected[input] = false;
	}
	signals[3] = 7.f;
	connected[3] = true;
	xmult::normalizeRing(signals, connected, 0.f);
	for (int input = 0; input < xmult::kInputCount; ++input) {
		assert(signals[input] == 7.f);
	}

	return 0;
}
