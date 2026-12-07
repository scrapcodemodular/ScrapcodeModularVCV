#include "Wonk.hpp"

#include <cstdio>

namespace {

const float kMinTime = 0.002f;
const float kMaxTime = 1.2f;
const float kMinReleaseTime = 0.02f;
const float kMinExtendedReleaseTime = 0.1f;
const float kMaxExtendedReleaseTime = 8.f;
const float kMinLoopTime = 0.02f;
const float kMaxLoopTime = 4.f;
const float kMinFastLoopTime = 0.001f;
const float kMaxFastLoopTime = 0.02f;
const float kHrAttackTime = 0.01f;
const float kVisualRefreshInterval = 1.f / 60.f;
const float kPanelXScale = (8.f * RACK_GRID_WIDTH) / 457.f;
const float kPanelYScale = RACK_GRID_HEIGHT / 1458.f;

const float kAttackLow[4] = {0.25f, 0.5f, 2.f, 4.f};
const float kAttackHigh[4] = {4.f, 2.f, 0.5f, 0.25f};
const float kReleaseLow[4] = {0.25f, 0.5f, 2.f, 4.f};
const float kReleaseHigh[4] = {4.f, 2.f, 0.5f, 0.25f};

struct MediumScrew : app::SvgScrew {
	MediumScrew() {
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/screw-medium.svg")));
	}
};

enum class TimeControl {
	ATTACK,
	RELEASE
};

struct TimeRange {
	float minimum;
	float maximum;
};

TimeRange getTimeRange(wonk::Type type, TimeControl control,
		bool fastLoop, bool longRelease) {
	if (type == wonk::Type::LOOP) {
		return fastLoop
			? TimeRange{kMinFastLoopTime, kMaxFastLoopTime}
			: TimeRange{kMinLoopTime, kMaxLoopTime};
	}
	if (control == TimeControl::ATTACK) {
		return TimeRange{kMinTime, kMaxTime};
	}
	return longRelease
		? TimeRange{kMinExtendedReleaseTime, kMaxExtendedReleaseTime}
		: TimeRange{kMinReleaseTime, kMaxTime};
}

wonk::Type getEnvelopeType(Wonk& module) {
	const int position = static_cast<int>(std::round(
		module.params[Wonk::TYPE_PARAM].getValue()));
	return static_cast<wonk::Type>(std::max(0, std::min(position, 2)));
}

TimeRange getTimeRange(Wonk& module, TimeControl control) {
	return getTimeRange(getEnvelopeType(module), control,
		module.fastLoop, module.longRelease);
}

struct RoundedDisplayParamQuantity : engine::ParamQuantity {
	std::string getDisplayValueString() override {
		char value[32];
		std::snprintf(value, sizeof(value), "%.0f", getDisplayValue());
		return value;
	}
};

struct SignedRoundedDisplayParamQuantity : RoundedDisplayParamQuantity {
	std::string getDisplayValueString() override {
		const float value = std::round(getDisplayValue());
		if (value == 0.f) {
			return "0";
		}
		char text[32];
		std::snprintf(text, sizeof(text), value > 0.f ? "+%.0f" : "%.0f", value);
		return text;
	}
};

struct TimeParamQuantity : engine::ParamQuantity {
	TimeControl control = TimeControl::ATTACK;

	float getDisplayValue() override {
		Wonk* wonkModule = getWonkModule();
		if (!wonkModule) {
			return 0.f;
		}
		const TimeRange range = getTimeRange(*wonkModule, control);
		return wonk::mapTime(getValue(), range.minimum, range.maximum) * 1000.f;
	}

	void setDisplayValue(float displayValue) override {
		Wonk* wonkModule = getWonkModule();
		if (!wonkModule || !std::isfinite(displayValue)) {
			return;
		}
		const TimeRange range = getTimeRange(*wonkModule, control);
		const float target = std::max(range.minimum,
			std::min(displayValue / 1000.f, range.maximum));
		setImmediateValue(wonk::positionForTime(target, range.minimum, range.maximum));
	}

	std::string getDisplayValueString() override {
		char value[32];
		std::snprintf(value, sizeof(value), "%.0f", getDisplayValue());
		return value;
	}

	std::string getLabel() override {
		Wonk* wonkModule = getWonkModule();
		if (control == TimeControl::ATTACK && wonkModule
				&& getEnvelopeType(*wonkModule) == wonk::Type::HR) {
			return "Hold";
		}
		return engine::ParamQuantity::getLabel();
	}

private:
	Wonk* getWonkModule() const {
		return module ? static_cast<Wonk*>(module) : nullptr;
	}
};

math::Vec panelPoint(float x, float y) {
	return math::Vec(x * kPanelXScale, y * kPanelYScale);
}

struct PanelPortWidget : app::PortWidget {
	PanelPortWidget() {
		box.size = math::Vec(23.7f, 23.7f);
	}

	void draw(const DrawArgs&) override {
	}
};

float getWonkedTime(float baseTime, float position, float low, float high, float minimum) {
	return std::max(minimum, baseTime * wonk::wonkMultiplier(position, low, high));
}

struct WonkPanel : Widget {
	Wonk* module;

	explicit WonkPanel(Wonk* module) : module(module) {
		box.size = math::Vec(8.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	}

	void draw(const DrawArgs& args) override {
		const faceplate::Mode mode = faceplate::policy.effectiveMode(
			module ? module->faceplateMode : faceplate::Mode::DEFAULT);
		const bool useBlackoutPanel = faceplate::usesBlackout(mode, settings::preferDarkPanels);
		const char* panelPath = useBlackoutPanel
			? "res/WONK/WONK-panel-blackout.png" : "res/WONK/WONK-panel.png";
		std::shared_ptr<window::Image> image =
			APP->window->loadImage(asset::plugin(pluginInstance, panelPath));
		if (!image || image->handle < 0) {
			static bool reported = false;
			if (!reported) {
				WARN("Could not load WONK panel artwork");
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

struct WonkSmallKnob : app::SvgKnob {
	WonkSmallKnob() {
		minAngle = -0.83f * M_PI;
		maxAngle = 0.83f * M_PI;
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/WONK/knob-small.svg")));
	}
};

struct WonkLargeKnob : app::SvgKnob {
	WonkLargeKnob() {
		minAngle = -0.83f * M_PI;
		maxAngle = 0.83f * M_PI;
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/WONK/knob-large.svg")));
	}
};

struct WonkSwitch : app::Switch {
	struct Frame {
		std::shared_ptr<window::Svg> svg;
		float rotation;
		math::Vec pivot;
	};

	std::vector<Frame> frames;

	WonkSwitch() {
		box.size = math::Vec(25.f, 25.f);
	}

	void addFrame(std::shared_ptr<window::Svg> svg, float rotation, math::Vec pivot) {
		frames.push_back({svg, rotation, pivot});
	}

	void draw(const DrawArgs& args) override {
		if (frames.empty()) {
			return;
		}
		engine::ParamQuantity* quantity = getParamQuantity();
		int frameIndex = 0;
		if (quantity) {
			frameIndex = std::max(0, std::min(
				static_cast<int>(std::round(quantity->getValue())),
				static_cast<int>(frames.size()) - 1));
		}
		const Frame& frame = frames[frameIndex];
		if (!frame.svg || !frame.svg->handle) {
			return;
		}

		nvgSave(args.vg);
		nvgTranslate(args.vg, box.size.x * 0.5f, box.size.y * 0.5f);
		nvgRotate(args.vg, frame.rotation);
		nvgTranslate(args.vg, -frame.pivot.x, -frame.pivot.y);
		frame.svg->draw(args.vg);
		nvgRestore(args.vg);
	}
};

struct WonkThreePositionSwitch : WonkSwitch {
	WonkThreePositionSwitch() {
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/WONK/switch-up.svg")),
			0.f, math::Vec(8.715f, 11.46f));
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/WONK/switch-centre.svg")),
			0.f, math::Vec(8.715f, 10.065f));
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/WONK/switch-up.svg")),
			static_cast<float>(M_PI), math::Vec(8.715f, 11.46f));
	}
};

void setJsonBool(json_t* rootJ, const char* key, bool value) {
	json_object_set_new(rootJ, key, json_boolean(value));
}

void readJsonBool(json_t* rootJ, const char* key, bool& value) {
	json_t* item = json_object_get(rootJ, key);
	if (json_is_boolean(item)) {
		value = json_is_true(item);
	}
}

} // namespace

Wonk::Wonk() {
	config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);

	TimeParamQuantity* attackQuantity = configParam<TimeParamQuantity>(
		ATTACK_PARAM, 0.f, 1.f, 0.f, "Attack", " ms");
	attackQuantity->control = TimeControl::ATTACK;
	const float defaultReleasePosition =
		wonk::positionForTime(0.1f, kMinReleaseTime, kMaxTime);
	TimeParamQuantity* releaseQuantity = configParam<TimeParamQuantity>(
		RELEASE_PARAM, 0.f, 1.f, defaultReleasePosition, "Release", " ms");
	releaseQuantity->control = TimeControl::RELEASE;
	configParam<SignedRoundedDisplayParamQuantity>(
		WONK_PARAM, 0.f, 1.f, 0.5f, "Wonk", "%", 0.f, 200.f, -100.f);
	configSwitch(MODE_PARAM, 0.f, 2.f, 1.f, "Mode", {"A", "R", "A+R"});
	configSwitch(TYPE_PARAM, 0.f, 2.f, 0.f, "Envelope type", {"A-R", "H-R", "Loop"});

	configInput(WONK_CV_INPUT, "Wonk CV");
	configInput(ATTACK_CV_INPUT, "Attack CV");
	configInput(RELEASE_CV_INPUT, "Release CV");
	for (int channel = 0; channel < 4; ++channel) {
		configInput(INPUT_1 + channel, string::f("Trigger/gate %d", channel + 1));
		configOutput(OUTPUT_1 + channel, string::f("Envelope %d", channel + 1));
	}
}

void Wonk::process(const ProcessArgs& args) {
	visualRefreshTimer += args.sampleTime;
	const bool updateVisuals = visualRefreshTimer >= kVisualRefreshInterval;
	if (updateVisuals) {
		visualRefreshTimer = 0.f;
	}

	const float attackPosition = wonk::controlValue(params[ATTACK_PARAM].getValue(),
		inputs[ATTACK_CV_INPUT].getVoltage(), inputs[ATTACK_CV_INPUT].isConnected());
	const float releasePosition = wonk::controlValue(params[RELEASE_PARAM].getValue(),
		inputs[RELEASE_CV_INPUT].getVoltage(), inputs[RELEASE_CV_INPUT].isConnected());
	const float wonkPosition = wonk::controlValue(params[WONK_PARAM].getValue(),
		inputs[WONK_CV_INPUT].getVoltage(), inputs[WONK_CV_INPUT].isConnected());

	const int modePosition = static_cast<int>(std::round(params[MODE_PARAM].getValue()));
	const int typePosition = static_cast<int>(std::round(params[TYPE_PARAM].getValue()));
	const wonk::Mode mode = static_cast<wonk::Mode>(std::max(0, std::min(modePosition, 2)));
	const wonk::Type type = static_cast<wonk::Type>(std::max(0, std::min(typePosition, 2)));

	const TimeRange attackRange =
		getTimeRange(type, TimeControl::ATTACK, fastLoop, longRelease);
	const TimeRange releaseRange =
		getTimeRange(type, TimeControl::RELEASE, fastLoop, longRelease);

	const float attackBase = attackTimeCache.get(
		attackPosition, attackRange.minimum, attackRange.maximum);
	const float releaseBase = releaseTimeCache.get(
		releasePosition, releaseRange.minimum, releaseRange.maximum);

	float inputVoltages[4];
	bool inputConnected[4];
	for (int channel = 0; channel < 4; ++channel) {
		inputVoltages[channel] = inputs[INPUT_1 + channel].getVoltage();
		inputConnected[channel] = inputs[INPUT_1 + channel].isConnected();
	}
	wonk::normalizeInputChain(inputVoltages, inputConnected);

	for (int channel = 0; channel < 4; ++channel) {
		const bool gateHigh = inputVoltages[channel] >= 1.f;
		const bool risingEdge = inputTriggers[channel].process(inputVoltages[channel]);
		const float attackTime = mode == wonk::Mode::RELEASE
			? attackBase
			: getWonkedTime(attackBase, wonkPosition, kAttackLow[channel],
				kAttackHigh[channel], attackRange.minimum);
		const float releaseTime = mode == wonk::Mode::ATTACK
			? releaseBase
			: getWonkedTime(releaseBase, wonkPosition, kReleaseLow[channel],
				kReleaseHigh[channel], releaseRange.minimum);

		envelopes[channel].process(args.sampleTime, risingEdge, gateHigh, type,
			gateMode, attackTime, releaseTime, kHrAttackTime);

		outputs[OUTPUT_1 + channel].setVoltage(10.f * envelopes[channel].level);
	}

	if (updateVisuals) {
		for (int channel = 0; channel < 4; ++channel) {
			lights[OUTPUT_1_LIGHT + channel].setBrightness(envelopes[channel].level);
		}
	}
}

json_t* Wonk::dataToJson() {
	json_t* rootJ = json_object();
	setJsonBool(rootJ, "gateMode", gateMode);
	setJsonBool(rootJ, "fastLoop", fastLoop);
	setJsonBool(rootJ, "longRelease", longRelease);
	json_object_set_new(rootJ, "faceplate", json_string(faceplate::modeName(faceplateMode)));
	return rootJ;
}

void Wonk::dataFromJson(json_t* rootJ) {
	json_t* item = json_object_get(rootJ, "gateMode");
	if (json_is_boolean(item)) {
		gateMode = json_is_true(item);
	}
	else {
		item = json_object_get(rootJ, "arGateJumper");
		if (json_is_boolean(item)) {
			gateMode = !json_is_true(item);
		}
	}

	item = json_object_get(rootJ, "fastLoop");
	if (json_is_boolean(item)) {
		fastLoop = json_is_true(item);
	}
	else {
		item = json_object_get(rootJ, "fastLoopJumper");
		if (json_is_boolean(item)) {
			fastLoop = !json_is_true(item);
		}
	}

	item = json_object_get(rootJ, "longRelease");
	if (json_is_boolean(item)) {
		longRelease = json_is_true(item);
	}
	else {
		item = json_object_get(rootJ, "longReleaseJumper");
		if (json_is_boolean(item)) {
			longRelease = !json_is_true(item);
		}
	}
	item = json_object_get(rootJ, "faceplate");
	if (json_is_string(item)) {
		faceplate::modeFromName(json_string_value(item), faceplateMode);
	}
	else {
		item = json_object_get(rootJ, "blackoutPanel");
		if (json_is_boolean(item) && json_is_true(item)) {
			faceplateMode = faceplate::Mode::BLACKOUT;
		}
	}
}

WonkWidget::WonkWidget(Wonk* module) {
	setModule(module);
	box.size = math::Vec(8.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	addChild(new WonkPanel(module));
	const math::Vec screwPositions[] = {
		panelPoint(85.f, 35.f), panelPoint(85.f, 1423.f)
	};
	for (const math::Vec& position : screwPositions) {
		addChild(createWidgetCentered<MediumScrew>(position));
	}

	addParam(createParamCentered<WonkLargeKnob>(
		panelPoint(308.f, 443.f), module, Wonk::WONK_PARAM));
	addParam(createParamCentered<WonkSmallKnob>(
		panelPoint(308.f, 613.f), module, Wonk::ATTACK_PARAM));
	addParam(createParamCentered<WonkSmallKnob>(
		panelPoint(308.f, 761.f), module, Wonk::RELEASE_PARAM));
	addInput(createInputCentered<PanelPortWidget>(
		panelPoint(115.f, 443.f), module, Wonk::WONK_CV_INPUT));
	addInput(createInputCentered<PanelPortWidget>(
		panelPoint(115.f, 613.f), module, Wonk::ATTACK_CV_INPUT));
	addInput(createInputCentered<PanelPortWidget>(
		panelPoint(115.f, 761.f), module, Wonk::RELEASE_CV_INPUT));
	addParam(createParamCentered<WonkThreePositionSwitch>(
		panelPoint(97.f, 262.f), module, Wonk::MODE_PARAM));
	addParam(createParamCentered<WonkThreePositionSwitch>(
		panelPoint(256.f, 262.f), module, Wonk::TYPE_PARAM));

	const math::Vec inputPositions[4] = {
		panelPoint(115.f, 919.f), panelPoint(115.f, 1032.f),
		panelPoint(115.f, 1146.f), panelPoint(115.f, 1259.f)
	};
	const math::Vec outputPositions[4] = {
		panelPoint(250.f, 919.f), panelPoint(250.f, 1032.f),
		panelPoint(250.f, 1146.f), panelPoint(250.f, 1259.f)
	};
	const math::Vec lightPositions[4] = {
		panelPoint(364.f, 919.f), panelPoint(364.f, 1032.f),
		panelPoint(364.f, 1146.f), panelPoint(364.f, 1259.f)
	};

	for (int channel = 0; channel < 4; ++channel) {
		addInput(createInputCentered<PanelPortWidget>(
			inputPositions[channel], module, Wonk::INPUT_1 + channel));
		addOutput(createOutputCentered<PanelPortWidget>(
			outputPositions[channel], module, Wonk::OUTPUT_1 + channel));
		addChild(createLightCentered<componentlibrary::SmallLight<componentlibrary::RedLight>>(
			lightPositions[channel], module, Wonk::OUTPUT_1_LIGHT + channel));
	}
}

void WonkWidget::appendContextMenu(Menu* menu) {
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Hardware jumper settings"));
	Wonk* wonkModule = dynamic_cast<Wonk*>(module);
	if (!wonkModule) {
		return;
	}
	menu->addChild(createBoolPtrMenuItem("Gate Mode (AR only)", "",
		&wonkModule->gateMode));
	menu->addChild(createBoolPtrMenuItem("Fast Loop", "", &wonkModule->fastLoop));
	menu->addChild(createBoolPtrMenuItem("Long Release", "", &wonkModule->longRelease));
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Faceplate"));
	menu->addChild(createCheckMenuItem("Default", "",
		[wonkModule]() { return faceplate::policy.effectiveMode(wonkModule->faceplateMode) == faceplate::Mode::DEFAULT; },
		[wonkModule]() { faceplate::policy.chooseMode(wonkModule->faceplateMode, faceplate::Mode::DEFAULT); }));
	menu->addChild(createCheckMenuItem("Classic", "",
		[wonkModule]() { return faceplate::policy.effectiveMode(wonkModule->faceplateMode) == faceplate::Mode::CLASSIC; },
		[wonkModule]() { faceplate::policy.chooseMode(wonkModule->faceplateMode, faceplate::Mode::CLASSIC); }));
	menu->addChild(createCheckMenuItem("Blackout", "",
		[wonkModule]() { return faceplate::policy.effectiveMode(wonkModule->faceplateMode) == faceplate::Mode::BLACKOUT; },
		[wonkModule]() { faceplate::policy.chooseMode(wonkModule->faceplateMode, faceplate::Mode::BLACKOUT); }));
	menu->addChild(new MenuSeparator);
	menu->addChild(createCheckMenuItem("Apply to all Scrapcode modules", "",
		[]() { return faceplate::policy.applyToAllModules; },
		[wonkModule]() {
			faceplate::policy.setApplyToAllModules(
				!faceplate::policy.applyToAllModules, wonkModule->faceplateMode);
		}));
}
