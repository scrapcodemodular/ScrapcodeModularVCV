#pragma once

#include "faceplate.hpp"
#include "plugin.hpp"
#include "quatt_dsp.hpp"

struct Quatt : Module {
	enum ParamIds {
		ATTENUVERTER_1_PARAM,
		ATTENUVERTER_2_PARAM,
		ATTENUVERTER_3_PARAM,
		ATTENUVERTER_4_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		INPUT_1,
		INPUT_2,
		INPUT_3,
		INPUT_4,
		NUM_INPUTS
	};
	enum OutputIds {
		OUTPUT_1,
		OUTPUT_2,
		OUTPUT_3,
		OUTPUT_4,
		NUM_OUTPUTS
	};

	faceplate::Mode faceplateMode = faceplate::Mode::DEFAULT;

	Quatt();
	void process(const ProcessArgs& args) override;
	json_t* dataToJson() override;
	void dataFromJson(json_t* rootJ) override;
};

struct QuattWidget : ModuleWidget {
	explicit QuattWidget(Quatt* module);
	void appendContextMenu(Menu* menu) override;
};
