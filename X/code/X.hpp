#pragma once

#include "faceplate.hpp"
#include "plugin.hpp"
#include "x_dsp.hpp"

struct XModule : Module {
	enum ParamIds {
		NUM_PARAMS
	};
	enum InputIds {
		UPPER_LEFT_INPUT,
		UPPER_RIGHT_INPUT,
		LOWER_RIGHT_INPUT,
		LOWER_LEFT_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		OUTPUT_1,
		OUTPUT_2,
		OUTPUT_3,
		OUTPUT_4,
		OUTPUT_5,
		OUTPUT_6,
		OUTPUT_7,
		OUTPUT_8,
		OUTPUT_9,
		OUTPUT_10,
		OUTPUT_11,
		OUTPUT_12,
		NUM_OUTPUTS
	};

	XModule();
	void process(const ProcessArgs& args) override;
	faceplate::Mode faceplateMode = faceplate::Mode::DEFAULT;
	json_t* dataToJson() override;
	void dataFromJson(json_t* rootJ) override;
};

struct XWidget : ModuleWidget {
	explicit XWidget(XModule* module);
	void appendContextMenu(Menu* menu) override;
};
