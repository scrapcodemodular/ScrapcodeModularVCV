#include "X.hpp"

namespace {

const float kPanelXScale = 4.f * RACK_GRID_WIDTH / 230.f;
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

struct XPanel : Widget {
	XModule* module;

	explicit XPanel(XModule* module) : module(module) {
		box.size = math::Vec(4.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	}

	void draw(const DrawArgs& args) override {
		const faceplate::Mode mode = faceplate::policy.effectiveMode(
			module ? module->faceplateMode : faceplate::Mode::DEFAULT);
		const bool useBlackoutPanel = faceplate::usesBlackout(mode, settings::preferDarkPanels);
		const char* panelPath = useBlackoutPanel
			? "res/X/X-panel-blackout.png" : "res/X/X-panel.png";
		std::shared_ptr<window::Image> image =
			APP->window->loadImage(asset::plugin(pluginInstance, panelPath));
		if (!image || image->handle < 0) {
			static bool reported = false;
			if (!reported) {
				WARN("Could not load X panel artwork");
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

math::Vec panelPoint(float x, float y) {
	return math::Vec(x * kPanelXScale, y * kPanelYScale);
}

} // namespace

XModule::XModule() {
	config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, 0);
	configInput(UPPER_LEFT_INPUT, "Upper-left");
	configInput(UPPER_RIGHT_INPUT, "Upper-right");
	configInput(LOWER_RIGHT_INPUT, "Lower-right");
	configInput(LOWER_LEFT_INPUT, "Lower-left");
	const char* sectionNames[xmult::kInputCount] = {
		"Upper-left", "Upper-right", "Lower-right", "Lower-left"
	};
	const char* outputOrder[xmult::kOutputsPerInput] = {
		"first", "second", "third"
	};
	for (int output = 0; output < NUM_OUTPUTS; ++output) {
		configOutput(OUTPUT_1 + output,
			string::f("%s %s",
				sectionNames[output / xmult::kOutputsPerInput],
				outputOrder[output % xmult::kOutputsPerInput]));
	}
}

void XModule::process(const ProcessArgs&) {
	float signals[xmult::kInputCount] = {};
	bool connected[xmult::kInputCount] = {};
	for (int input = 0; input < xmult::kInputCount; ++input) {
		connected[input] = inputs[UPPER_LEFT_INPUT + input].isConnected();
		if (connected[input]) {
			signals[input] = inputs[UPPER_LEFT_INPUT + input].getVoltage();
		}
	}
	xmult::normalizeRing(signals, connected, 0.f);
	for (int output = 0; output < NUM_OUTPUTS; ++output) {
		outputs[OUTPUT_1 + output].setChannels(1);
	}

	for (int input = 0; input < xmult::kInputCount; ++input) {
		for (int output = 0; output < xmult::kOutputsPerInput; ++output) {
			outputs[OUTPUT_1 + input * xmult::kOutputsPerInput + output]
				.setVoltage(signals[input]);
		}
	}
}

json_t* XModule::dataToJson() {
	json_t* rootJ = json_object();
	json_object_set_new(rootJ, "faceplate", json_string(faceplate::modeName(faceplateMode)));
	return rootJ;
}

void XModule::dataFromJson(json_t* rootJ) {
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

XWidget::XWidget(XModule* module) {
	setModule(module);
	box.size = math::Vec(4.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	addChild(new XPanel(module));
	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 35.f)));
	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 1423.f)));

	const float inputX[xmult::kInputCount] = {
		57.5f, 170.5f, 170.5f, 57.5f
	};
	const float inputY[xmult::kInputCount] = {
		648.f, 648.f, 810.f, 810.f
	};
	const float outputX[xmult::kInputCount] = {
		57.5f, 170.5f, 170.5f, 57.5f
	};
	const float outputY[xmult::kInputCount][xmult::kOutputsPerInput] = {
		{187.f, 340.f, 493.f},
		{187.f, 340.f, 493.f},
		{964.f, 1117.f, 1270.f},
		{964.f, 1117.f, 1270.f}
	};
	for (int input = 0; input < xmult::kInputCount; ++input) {
		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(inputX[input], inputY[input]), module,
			XModule::UPPER_LEFT_INPUT + input));
		for (int output = 0; output < xmult::kOutputsPerInput; ++output) {
			addOutput(createOutputCentered<PanelPortWidget>(
				panelPoint(outputX[input], outputY[input][output]), module,
				XModule::OUTPUT_1 + input * xmult::kOutputsPerInput + output));
		}
	}

}

void XWidget::appendContextMenu(Menu* menu) {
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Faceplate"));
	XModule* xModule = dynamic_cast<XModule*>(module);
	if (!xModule) {
		return;
	}
	menu->addChild(createCheckMenuItem("Default", "",
		[xModule]() { return faceplate::policy.effectiveMode(xModule->faceplateMode) == faceplate::Mode::DEFAULT; },
		[xModule]() { faceplate::policy.chooseMode(xModule->faceplateMode, faceplate::Mode::DEFAULT); }));
	menu->addChild(createCheckMenuItem("Classic", "",
		[xModule]() { return faceplate::policy.effectiveMode(xModule->faceplateMode) == faceplate::Mode::CLASSIC; },
		[xModule]() { faceplate::policy.chooseMode(xModule->faceplateMode, faceplate::Mode::CLASSIC); }));
	menu->addChild(createCheckMenuItem("Blackout", "",
		[xModule]() { return faceplate::policy.effectiveMode(xModule->faceplateMode) == faceplate::Mode::BLACKOUT; },
		[xModule]() { faceplate::policy.chooseMode(xModule->faceplateMode, faceplate::Mode::BLACKOUT); }));
	menu->addChild(new MenuSeparator);
	menu->addChild(createCheckMenuItem("Apply to all Scrapcode modules", "",
		[]() { return faceplate::policy.applyToAllModules; },
		[xModule]() {
			faceplate::policy.setApplyToAllModules(
				!faceplate::policy.applyToAllModules, xModule->faceplateMode);
		}));
}
