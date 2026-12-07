#include "Quatt.hpp"

namespace {

const float kPanelXScale = 6.f * RACK_GRID_WIDTH / 343.f;
const float kPanelYScale = RACK_GRID_HEIGHT / 1458.f;

struct MediumScrew : app::SvgScrew {
	MediumScrew() {
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/screw-medium.svg")));
	}
};

struct PanelPortWidget : app::PortWidget {
	PanelPortWidget() {
		box.size = math::Vec(18.f, 18.f);
	}

	void draw(const DrawArgs&) override {
	}
};

struct QuattPanel : Widget {
	Quatt* module;

	explicit QuattPanel(Quatt* module) : module(module) {
		box.size = math::Vec(6.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	}

	void draw(const DrawArgs& args) override {
		const faceplate::Mode mode = faceplate::policy.effectiveMode(
			module ? module->faceplateMode : faceplate::Mode::DEFAULT);
		const bool useBlackoutPanel = faceplate::usesBlackout(mode, settings::preferDarkPanels);
		const char* panelPath = useBlackoutPanel
			? "res/QUATT/QUATT-panel-blackout.png" : "res/QUATT/QUATT-panel.png";
		std::shared_ptr<window::Image> image =
			APP->window->loadImage(asset::plugin(pluginInstance, panelPath));
		if (!image || image->handle < 0) {
			static bool reported = false;
			if (!reported) {
				WARN("Could not load QUATT panel artwork");
				reported = true;
			}
			return;
		}

		nvgBeginPath(args.vg);
		nvgRect(args.vg, 0.f, 0.f, box.size.x, box.size.y);
		nvgFillPaint(args.vg, nvgImagePattern(args.vg, 0.f, 0.f,
			box.size.x, box.size.y, 0.f, image->handle, 1.f));
		nvgFill(args.vg);
	}
};

struct QuattSmallKnob : app::SvgKnob {
	QuattSmallKnob() {
		minAngle = -0.83f * M_PI;
		maxAngle = 0.83f * M_PI;
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/QUATT/knob-small.svg")));
	}
};

struct WholePercentParamQuantity : engine::ParamQuantity {
	std::string getDisplayValueString() override {
		return string::f("%.0f", getDisplayValue());
	}
};

math::Vec panelPoint(float x, float y) {
	return math::Vec(x * kPanelXScale, y * kPanelYScale);
}

} // namespace

Quatt::Quatt() {
	config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, 0);
	for (int channel = 0; channel < quatt::kInputCount; ++channel) {
		configParam<WholePercentParamQuantity>(
			ATTENUVERTER_1_PARAM + channel, -1.f, 1.f, 0.f,
			string::f("Attenuverter %d", channel + 1), "%", 0.f, 100.f);
		configInput(INPUT_1 + channel, string::f("Channel %d", channel + 1));
		configOutput(OUTPUT_1 + channel, string::f("Channel %d", channel + 1));
	}
}

void Quatt::process(const ProcessArgs&) {
	float signals[quatt::kInputCount] = {};
	bool connected[quatt::kInputCount] = {};

	for (int input = 0; input < quatt::kInputCount; ++input) {
		connected[input] = inputs[INPUT_1 + input].isConnected();
		if (connected[input]) {
			signals[input] = inputs[INPUT_1 + input].getVoltage();
		}
	}
	quatt::normalizeInputChain(signals, connected);

	for (int input = 0; input < quatt::kInputCount; ++input) {
		outputs[OUTPUT_1 + input].setChannels(1);
		const float amount = params[ATTENUVERTER_1_PARAM + input].getValue();
		outputs[OUTPUT_1 + input].setVoltage(
			quatt::attenuvert(signals[input], amount));
	}
}

json_t* Quatt::dataToJson() {
	json_t* rootJ = json_object();
	json_object_set_new(rootJ, "faceplate", json_string(faceplate::modeName(faceplateMode)));
	return rootJ;
}

void Quatt::dataFromJson(json_t* rootJ) {
	json_t* faceplateJ = json_object_get(rootJ, "faceplate");
	if (json_is_string(faceplateJ)) {
		faceplate::modeFromName(json_string_value(faceplateJ), faceplateMode);
	}
	else {
		json_t* panelJ = json_object_get(rootJ, "blackoutPanel");
		if (json_is_boolean(panelJ) && json_is_true(panelJ)) {
			faceplateMode = faceplate::Mode::BLACKOUT;
		}
	}
}

QuattWidget::QuattWidget(Quatt* module) {
	setModule(module);
	box.size = math::Vec(6.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	addChild(new QuattPanel(module));

	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 35.f)));
	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 1423.f)));

	const float knobY[quatt::kInputCount] = {
		242.f, 401.f, 559.f, 718.f
	};
	const float jackY[quatt::kInputCount] = {
		920.f, 1032.f, 1145.f, 1257.f
	};
	for (int channel = 0; channel < quatt::kInputCount; ++channel) {
		addParam(createParamCentered<QuattSmallKnob>(
			panelPoint(207.f, knobY[channel]), module,
			Quatt::ATTENUVERTER_1_PARAM + channel));
		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(104.f, jackY[channel]), module, Quatt::INPUT_1 + channel));
		addOutput(createOutputCentered<PanelPortWidget>(
			panelPoint(240.f, jackY[channel]), module, Quatt::OUTPUT_1 + channel));
	}
}

void QuattWidget::appendContextMenu(Menu* menu) {
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Faceplate"));
	Quatt* quattModule = dynamic_cast<Quatt*>(module);
	if (!quattModule) {
		return;
	}
	menu->addChild(createCheckMenuItem("Default", "",
		[quattModule]() { return faceplate::policy.effectiveMode(quattModule->faceplateMode) == faceplate::Mode::DEFAULT; },
		[quattModule]() { faceplate::policy.chooseMode(quattModule->faceplateMode, faceplate::Mode::DEFAULT); }));
	menu->addChild(createCheckMenuItem("Classic", "",
		[quattModule]() { return faceplate::policy.effectiveMode(quattModule->faceplateMode) == faceplate::Mode::CLASSIC; },
		[quattModule]() { faceplate::policy.chooseMode(quattModule->faceplateMode, faceplate::Mode::CLASSIC); }));
	menu->addChild(createCheckMenuItem("Blackout", "",
		[quattModule]() { return faceplate::policy.effectiveMode(quattModule->faceplateMode) == faceplate::Mode::BLACKOUT; },
		[quattModule]() { faceplate::policy.chooseMode(quattModule->faceplateMode, faceplate::Mode::BLACKOUT); }));
	menu->addChild(new MenuSeparator);
	menu->addChild(createCheckMenuItem("Apply to all Scrapcode modules", "",
		[]() { return faceplate::policy.applyToAllModules; },
		[quattModule]() {
			faceplate::policy.setApplyToAllModules(
				!faceplate::policy.applyToAllModules, quattModule->faceplateMode);
		}));
}
