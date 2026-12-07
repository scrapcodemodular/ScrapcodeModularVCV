#pragma once

#include "faceplate.hpp"
#include "plugin.hpp"
#include "orand_dsp.hpp"

struct Orand : Module {
	enum ParamIds {
		NUM_PARAMS
	};
	enum InputIds {
		OR_1_INPUT_1,
		OR_1_INPUT_2,
		OR_1_INPUT_3,
		OR_2_INPUT_1,
		OR_2_INPUT_2,
		OR_2_INPUT_3,
		AND_1_INPUT_1,
		AND_1_INPUT_2,
		AND_2_INPUT_1,
		AND_2_INPUT_2,
		NUM_INPUTS
	};
	enum OutputIds {
		OR_1_OUTPUT,
		OR_2_OUTPUT,
		AND_1_OUTPUT,
		AND_2_OUTPUT,
		NUM_OUTPUTS
	};

	Orand();
	void process(const ProcessArgs& args) override;
	faceplate::Mode faceplateMode = faceplate::Mode::DEFAULT;
	json_t* dataToJson() override;
	void dataFromJson(json_t* rootJ) override;
};

struct OrandWidget : ModuleWidget {
	explicit OrandWidget(Orand* module);
	void appendContextMenu(Menu* menu) override;
};
