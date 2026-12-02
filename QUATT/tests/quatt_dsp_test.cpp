#include "quatt_dsp.hpp"

#include <cassert>
#include <cmath>

int main() {
	float signals[quatt::kInputCount] = {};
	bool connected[quatt::kInputCount] = {};
	quatt::normalizeInputChain(signals, connected);
	for (int input = 0; input < quatt::kInputCount; ++input) {
		assert(signals[input] == 10.f);
	}

	signals[0] = -4.f;
	signals[1] = 3.f;
	signals[2] = 0.f;
	signals[3] = 0.f;
	connected[0] = true;
	connected[1] = true;
	connected[2] = false;
	connected[3] = false;
	quatt::normalizeInputChain(signals, connected);
	assert(signals[0] == -4.f);
	assert(signals[1] == 3.f);
	assert(signals[2] == 3.f);
	assert(signals[3] == 3.f);

	assert(quatt::attenuvert(8.f, 1.f) == 8.f);
	assert(quatt::attenuvert(8.f, 0.f) == 0.f);
	assert(quatt::attenuvert(8.f, -1.f) == -8.f);
	assert(std::fabs(quatt::attenuvert(8.f, 0.25f) - 2.f) < 1e-6f);
	assert(quatt::attenuvert(8.f, 2.f) == 8.f);
	assert(quatt::attenuvert(8.f, -2.f) == -8.f);
	return 0;
}
