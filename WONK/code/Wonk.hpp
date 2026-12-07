#pragma once

#include "faceplate.hpp"
#include "plugin.hpp"
#include "wonk_dsp.hpp"

struct Wonk : Module {
	enum ParamIds {
		ATTACK_PARAM,
		RELEASE_PARAM,
		WONK_PARAM,
		MODE_PARAM,
		TYPE_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		INPUT_1,
		INPUT_2,
		INPUT_3,
		INPUT_4,
		WONK_CV_INPUT,
		ATTACK_CV_INPUT,
		RELEASE_CV_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		OUTPUT_1,
		OUTPUT_2,
		OUTPUT_3,
		OUTPUT_4,
		NUM_OUTPUTS
	};
	enum LightIds {
		OUTPUT_1_LIGHT,
		OUTPUT_2_LIGHT,
		OUTPUT_3_LIGHT,
		OUTPUT_4_LIGHT,
		NUM_LIGHTS
	};

	bool gateMode = false;
	bool fastLoop = false;
	bool longRelease = false;
	faceplate::Mode faceplateMode = faceplate::Mode::DEFAULT;

	dsp::SchmittTrigger inputTriggers[4];
	wonk::Envelope envelopes[4];
	wonk::TimeMapCache attackTimeCache;
	wonk::TimeMapCache releaseTimeCache;
	float visualRefreshTimer = 0.f;

	Wonk();
	void process(const ProcessArgs& args) override;
	json_t* dataToJson() override;
	void dataFromJson(json_t* rootJ) override;
};

struct WonkWidget : ModuleWidget {
	explicit WonkWidget(Wonk* module);
	void appendContextMenu(Menu* menu) override;
};
