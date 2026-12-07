#pragma once

#include <atomic>
#include <cstdint>

#include "faceplate.hpp"
#include "plugin.hpp"
#include "axiom_dsp.hpp"

struct Axiom : Module {
	enum ParamIds {
		CLOCK_PARAM,
		MODE_PARAM,
		LINK_PARAM,
		RESET_BUTTON_PARAM,
		HITS_1_PARAM,
		HITS_2_PARAM,
		HITS_3_PARAM,
		HITS_4_PARAM,
		SECONDARY_1_PARAM,
		SECONDARY_2_PARAM,
		SECONDARY_3_PARAM,
		SECONDARY_4_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		RESET_INPUT,
		NEXT_STEP_INPUT,
		HITS_CV_1_INPUT,
		HITS_CV_2_INPUT,
		HITS_CV_3_INPUT,
		HITS_CV_4_INPUT,
		SECONDARY_CV_1_INPUT,
		SECONDARY_CV_2_INPUT,
		SECONDARY_CV_3_INPUT,
		SECONDARY_CV_4_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		CLOCK_OUTPUT,
		LANE_1_OUTPUT,
		LANE_2_OUTPUT,
		LANE_3_OUTPUT,
		LANE_4_OUTPUT,
		NUM_OUTPUTS
	};
	enum LightIds {
		CLOCK_LIGHT,
		LANE_1_LIGHT,
		LANE_2_LIGHT,
		LANE_3_LIGHT,
		LANE_4_LIGHT,
		NUM_LIGHTS
	};

	axiom::Lane lanes[axiom::kLaneCount];
	dsp::SchmittTrigger resetInputTrigger;
	dsp::SchmittTrigger resetButtonTrigger;
	dsp::SchmittTrigger nextStepTrigger;
	dsp::PulseGenerator clockPulse;
	dsp::PulseGenerator clockLightPulse;
	dsp::PulseGenerator lanePulses[axiom::kLaneCount];
	dsp::PulseGenerator laneLightPulses[axiom::kLaneCount];
	float visualRefreshTimer = 0.f;
	float clockPhase = 0.f;
	float tempo = 120.f;
	axiom::Mode mode = axiom::Mode::SPLIT;
	faceplate::Mode faceplateMode = faceplate::Mode::DEFAULT;
	std::atomic<std::uint64_t> displayLanes[axiom::kLaneCount];
	std::atomic<std::uint16_t> displayStatus;

	Axiom();
	void process(const ProcessArgs& args) override;
	json_t* dataToJson() override;
	void dataFromJson(json_t* rootJ) override;
	void publishDisplayState();
	void resetSequencer();
	void advanceSequencer();
};

struct AxiomWidget : ModuleWidget {
	explicit AxiomWidget(Axiom* module);
	void appendContextMenu(Menu* menu) override;
};
