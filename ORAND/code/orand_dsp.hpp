#pragma once

#include <algorithm>

namespace orand {

constexpr int kOrInputCount = 3;
constexpr int kAndInputCount = 2;
constexpr float kDiodeDrop = 0.6f;

inline float orGate(float first, float second, float third) {
	const float highest = std::max(0.f, std::max(first, std::max(second, third)));
	return std::max(0.f, highest - kDiodeDrop);
}

inline float andGate(float first, float second) {
	return std::max(0.f, std::min(first, second) - 2.f * kDiodeDrop);
}

inline float normalInput(bool connected, float voltage, float normalVoltage) {
	return connected ? voltage : normalVoltage;
}

inline float orInputVoltage(int gate, int input, bool connected, float voltage,
		float or1Voltage) {
	const float normalVoltage = gate == 1 && input == kOrInputCount - 1
		? or1Voltage : 0.f;
	return normalInput(connected, voltage, normalVoltage);
}

inline float andInputVoltage(int gate, int input, bool connected, float voltage,
		float orVoltage, float and1Voltage) {
	const float normalVoltage = input == 0
		? orVoltage
		: gate == 1 && input == kAndInputCount - 1 ? and1Voltage : 0.f;
	return normalInput(connected, voltage, normalVoltage);
}

} // namespace orand
