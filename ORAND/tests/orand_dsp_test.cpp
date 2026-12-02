#include "orand_dsp.hpp"

#include <cassert>
#include <cmath>

int main() {
	assert(orand::orGate(0.f, 0.f, 0.f) == 0.f);
	assert(std::fabs(orand::orGate(5.f, 0.f, 0.f) - 4.4f) < 1e-6f);
	assert(std::fabs(orand::orGate(2.f, 5.f, 1.f) - 4.4f) < 1e-6f);
	assert(orand::orGate(-5.f, 0.f, 0.f) == 0.f);
	assert(std::fabs(orand::andGate(5.f, 5.f) - 3.8f) < 1e-6f);
	assert(orand::andGate(5.f, 0.f) == 0.f);
	assert(orand::andGate(-5.f, 5.f) == 0.f);
	assert(orand::normalInput(false, 0.f, 4.f) == 4.f);
	assert(orand::normalInput(true, 3.f, 4.f) == 3.f);
	assert(orand::orInputVoltage(1, orand::kOrInputCount - 1,
		false, 0.f, 4.4f) == 4.4f);
	assert(orand::orInputVoltage(1, orand::kOrInputCount - 1,
		true, 3.f, 4.4f) == 3.f);
	assert(orand::andInputVoltage(1, orand::kAndInputCount - 1,
		false, 0.f, 0.f, 2.4f) == 2.4f);
	assert(orand::andInputVoltage(1, orand::kAndInputCount - 1,
		true, 3.f, 0.f, 2.4f) == 3.f);
	return 0;
}
