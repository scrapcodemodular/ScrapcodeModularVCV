#include "Orand.hpp"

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

struct OrandPanel : Widget {
	Orand* module;

	explicit OrandPanel(Orand* module) : module(module) {
		box.size = math::Vec(4.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	}

	void draw(const DrawArgs& args) override {
		const faceplate::Mode mode = faceplate::policy.effectiveMode(
			module ? module->faceplateMode : faceplate::Mode::DEFAULT);
		const bool useBlackoutPanel = faceplate::usesBlackout(mode, settings::preferDarkPanels);
		const char* panelPath = useBlackoutPanel
			? "res/ORAND/ORAND-panel-blackout.png" : "res/ORAND/ORAND-panel.png";
		std::shared_ptr<window::Image> image =
			APP->window->loadImage(asset::plugin(pluginInstance, panelPath));
		if (!image || image->handle < 0) {
			static bool reported = false;
			if (!reported) {
				WARN("Could not load ORAND panel artwork");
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

Orand::Orand() {
	config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, 0);
	const char* inputNames[NUM_INPUTS] = {
		"OR 1 first", "OR 1 second", "OR 1 third",
		"OR 2 first", "OR 2 second", "OR 2 third",
		"AND 1 first", "AND 1 second",
		"AND 2 first", "AND 2 second"
	};
	for (int input = 0; input < NUM_INPUTS; ++input) {
		configInput(input, inputNames[input]);
	}
	configOutput(OR_1_OUTPUT, "OR 1");
	configOutput(OR_2_OUTPUT, "OR 2");
	configOutput(AND_1_OUTPUT, "AND 1");
	configOutput(AND_2_OUTPUT, "AND 2");
}

void Orand::process(const ProcessArgs&) {
	for (int gate = 0; gate < 2; ++gate) {
		float signals[orand::kOrInputCount] = {};
		for (int input = 0; input < orand::kOrInputCount; ++input) {
			const int inputId = OR_1_INPUT_1 + gate * orand::kOrInputCount + input;
			const bool connected = inputs[inputId].isConnected();
			const float voltage = connected ? inputs[inputId].getVoltage() : 0.f;
			signals[input] = orand::orInputVoltage(gate, input, connected,
				voltage, outputs[OR_1_OUTPUT].getVoltage());
		}
		outputs[OR_1_OUTPUT + gate].setChannels(1);
		outputs[OR_1_OUTPUT + gate].setVoltage(
			orand::orGate(signals[0], signals[1], signals[2]));
	}

	for (int gate = 0; gate < 2; ++gate) {
		const int firstInput = AND_1_INPUT_1 + gate * 2;
		const int secondInput = firstInput + 1;
		const bool firstConnected = inputs[firstInput].isConnected();
		const bool secondConnected = inputs[secondInput].isConnected();
		const float firstVoltage =
			firstConnected ? inputs[firstInput].getVoltage() : 0.f;
		const float first = orand::andInputVoltage(gate, 0, firstConnected,
			firstVoltage, outputs[OR_1_OUTPUT + gate].getVoltage(), 0.f);
		const float secondVoltage =
			secondConnected ? inputs[secondInput].getVoltage() : 0.f;
		const float second = orand::andInputVoltage(gate, 1, secondConnected,
			secondVoltage, outputs[OR_1_OUTPUT + gate].getVoltage(),
			outputs[AND_1_OUTPUT].getVoltage());
		outputs[AND_1_OUTPUT + gate].setChannels(1);
		outputs[AND_1_OUTPUT + gate].setVoltage(orand::andGate(first, second));
	}
}

json_t* Orand::dataToJson() {
	json_t* rootJ = json_object();
	json_object_set_new(rootJ, "faceplate", json_string(faceplate::modeName(faceplateMode)));
	return rootJ;
}

void Orand::dataFromJson(json_t* rootJ) {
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

OrandWidget::OrandWidget(Orand* module) {
	setModule(module);
	box.size = math::Vec(4.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	addChild(new OrandPanel(module));
	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 35.f)));
	addChild(createWidgetCentered<MediumScrew>(
		panelPoint(85.f, 1423.f)));

	const float jackX[2] = {57.5f, 170.5f};
	const float orInputY[3] = {187.f, 340.f, 493.f};
	for (int gate = 0; gate < 2; ++gate) {
		for (int input = 0; input < orand::kOrInputCount; ++input) {
			addInput(createInputCentered<PanelPortWidget>(
				panelPoint(jackX[gate], orInputY[input]), module,
				Orand::OR_1_INPUT_1 + gate * orand::kOrInputCount + input));
		}
		addOutput(createOutputCentered<PanelPortWidget>(
			panelPoint(jackX[gate], 648.f), module, Orand::OR_1_OUTPUT + gate));

		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(jackX[gate], 964.f), module, Orand::AND_1_INPUT_1 + gate * 2));
		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(jackX[gate], 1117.f), module, Orand::AND_1_INPUT_2 + gate * 2));
		addOutput(createOutputCentered<PanelPortWidget>(
			panelPoint(jackX[gate], 1270.f), module, Orand::AND_1_OUTPUT + gate));
	}
}

void OrandWidget::appendContextMenu(Menu* menu) {
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Faceplate"));
	Orand* orandModule = dynamic_cast<Orand*>(module);
	if (!orandModule) {
		return;
	}
	menu->addChild(createCheckMenuItem("Default", "",
		[orandModule]() { return faceplate::policy.effectiveMode(orandModule->faceplateMode) == faceplate::Mode::DEFAULT; },
		[orandModule]() { faceplate::policy.chooseMode(orandModule->faceplateMode, faceplate::Mode::DEFAULT); }));
	menu->addChild(createCheckMenuItem("Classic", "",
		[orandModule]() { return faceplate::policy.effectiveMode(orandModule->faceplateMode) == faceplate::Mode::CLASSIC; },
		[orandModule]() { faceplate::policy.chooseMode(orandModule->faceplateMode, faceplate::Mode::CLASSIC); }));
	menu->addChild(createCheckMenuItem("Blackout", "",
		[orandModule]() { return faceplate::policy.effectiveMode(orandModule->faceplateMode) == faceplate::Mode::BLACKOUT; },
		[orandModule]() { faceplate::policy.chooseMode(orandModule->faceplateMode, faceplate::Mode::BLACKOUT); }));
	menu->addChild(new MenuSeparator);
	menu->addChild(createCheckMenuItem("Apply to all Scrapcode modules", "",
		[]() { return faceplate::policy.applyToAllModules; },
		[orandModule]() {
			faceplate::policy.setApplyToAllModules(
				!faceplate::policy.applyToAllModules, orandModule->faceplateMode);
		}));
}
