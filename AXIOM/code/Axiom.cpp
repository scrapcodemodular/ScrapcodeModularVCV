#include "Axiom.hpp"

#include <cstdio>

namespace {

const float kTriggerVoltage = 6.5f;
const float kTriggerLength = 0.002f;
const float kLightLength = 0.04f;
const float kVisualRefreshInterval = 1.f / 60.f;
const float kPanelXScale = 300.f / 1150.f;
const float kPanelYScale = RACK_GRID_HEIGHT / 1458.f;

struct MediumScrew : app::SvgScrew {
	MediumScrew() {
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/screw-medium.svg")));
	}
};

struct RoundedDisplayParamQuantity : engine::ParamQuantity {
	std::string getDisplayValueString() override {
		char value[32];
		std::snprintf(value, sizeof(value), "%.0f", getDisplayValue());
		return value;
	}
};

struct LaneHitsParamQuantity : engine::ParamQuantity {
	int lane = -1;

	std::string getDisplayValueString() override {
		if (!module || lane < 0 || lane >= axiom::kLaneCount) {
			return "";
		}
		const std::uint64_t state =
			static_cast<Axiom*>(module)->displayLanes[lane].load(std::memory_order_relaxed);
		const int steps = (state >> 16) & 0x1f;
		const int hits = (state >> 21) & 0x1f;
		return string::f("%d/%d", hits, steps);
	}
};

struct LaneSecondaryParamQuantity : engine::ParamQuantity {
	int lane = -1;

	std::string getLabel() override {
		if (!module || lane < 0 || lane >= axiom::kLaneCount) {
			return "";
		}
		const bool steps = usesSteps();
		return string::f("Lane %d %s", lane + 1, steps ? "Steps" : "Offset");
	}

	std::string getDisplayValueString() override {
		if (!module || lane < 0 || lane >= axiom::kLaneCount) {
			return "";
		}
		const auto* axiomModule = static_cast<Axiom*>(module);
		const std::uint64_t state =
			axiomModule->displayLanes[lane].load(std::memory_order_relaxed);
		const int value = usesSteps()
			? static_cast<int>((state >> 16) & 0x1f)
			: static_cast<int>((state >> 26) & 0x1f);
		return string::f("%d", value);
	}

private:
	bool usesSteps() const {
		const auto* axiomModule = static_cast<Axiom*>(module);
		const int mode = axiomModule->displayStatus.load(std::memory_order_relaxed) & 0x3;
		return mode == static_cast<int>(axiom::Mode::STEPS)
			|| (mode == static_cast<int>(axiom::Mode::SPLIT) && lane == 0);
	}
};

struct PanelPortWidget : app::PortWidget {
	PanelPortWidget() {
		box.size = math::Vec(18.f, 18.f);
	}

	void draw(const DrawArgs&) override {
	}
};

std::uint64_t encodeLaneDisplay(const axiom::Lane& lane) {
	std::uint64_t pattern = 0;
	for (int step = 0; step < lane.steps; ++step) {
		if (lane.pattern[step]) {
			pattern |= std::uint64_t(1) << step;
		}
	}

	return pattern
		| (std::uint64_t(lane.steps & 0x1f) << 16)
		| (std::uint64_t(lane.hits & 0x1f) << 21)
		| (std::uint64_t(lane.offset & 0x1f) << 26)
		| (std::uint64_t((lane.lastStep + 1) & 0x1f) << 31);
}

struct DotMatrixGlyph {
	char character;
	const char* rows[7];
};

const DotMatrixGlyph* dotMatrixGlyph(char character) {
	// The original renderer used Rack's ShareTechMono-Regular.ttf.
	static const DotMatrixGlyph glyphs[] = {
		{'0', {"01110", "10001", "10011", "10101", "11001", "10001", "01110"}},
		{'1', {"00100", "01100", "00100", "00100", "00100", "00100", "01110"}},
		{'2', {"01110", "10001", "00001", "00010", "00100", "01000", "11111"}},
		{'3', {"11110", "00001", "00001", "01110", "00001", "00001", "11110"}},
		{'4', {"00010", "00110", "01010", "10010", "11111", "00010", "00010"}},
		{'5', {"11111", "10000", "10000", "11110", "00001", "00001", "11110"}},
		{'6', {"01110", "10000", "10000", "11110", "10001", "10001", "01110"}},
		{'7', {"11111", "00001", "00010", "00100", "01000", "01000", "01000"}},
		{'8', {"01110", "10001", "10001", "01110", "10001", "10001", "01110"}},
		{'9', {"01110", "10001", "10001", "01111", "00001", "00001", "01110"}},
		{'*', {"00000", "10101", "01110", "11111", "01110", "10101", "00000"}},
		{'-', {"00000", "00000", "00000", "11111", "00000", "00000", "00000"}},
		{'|', {"00100", "00100", "00100", "00100", "00100", "00100", "00100"}},
		{':', {"00000", "00100", "00100", "00000", "00100", "00100", "00000"}},
		{'M', {"10001", "11011", "10101", "10101", "10001", "10001", "10001"}},
		{'O', {"01110", "10001", "10001", "10001", "10001", "10001", "01110"}},
		{'S', {"01111", "10000", "10000", "01110", "00001", "00001", "11110"}},
		{'b', {"10000", "10000", "10110", "11001", "10001", "10001", "11110"}},
		{'d', {"00001", "00001", "01101", "10011", "10001", "10001", "01111"}},
		{'e', {"00000", "01110", "10001", "11111", "10000", "10001", "01110"}},
		{'f', {"00110", "01001", "01000", "11100", "01000", "01000", "01000"}},
		{'i', {"00100", "00000", "01100", "00100", "00100", "00100", "01110"}},
		{'l', {"01100", "00100", "00100", "00100", "00100", "00100", "01110"}},
		{'m', {"00000", "11010", "10101", "10101", "10101", "10101", "10101"}},
		{'n', {"00000", "11110", "10001", "10001", "10001", "10001", "10001"}},
		{'o', {"00000", "00000", "01110", "10001", "10001", "10001", "01110"}},
		{'p', {"00000", "11110", "10001", "10001", "11110", "10000", "10000"}},
		{'s', {"00000", "01111", "10000", "01110", "00001", "00001", "11110"}},
		{'t', {"00100", "00100", "11111", "00100", "00100", "00100", "00011"}}
	};

	for (const DotMatrixGlyph& glyph : glyphs) {
		if (glyph.character == character) {
			return &glyph;
		}
	}
	return nullptr;
}

struct AxiomLargeKnob : app::SvgKnob {
	AxiomLargeKnob() {
		minAngle = -0.83f * M_PI;
		maxAngle = 0.83f * M_PI;
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/AXIOM/knob-large.svg")));
	}
};

struct AxiomSmallKnob : app::SvgKnob {
	AxiomSmallKnob() {
		minAngle = -0.83f * M_PI;
		maxAngle = 0.83f * M_PI;
		setSvg(window::Svg::load(asset::plugin(pluginInstance, "res/AXIOM/knob-small.svg")));
	}
};

struct AxiomSwitch : app::Switch {
	struct Frame {
		std::shared_ptr<window::Svg> svg;
		float rotation;
		math::Vec pivot;
	};

	std::vector<Frame> frames;

	AxiomSwitch() {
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

struct AxiomModeSwitch : AxiomSwitch {
	AxiomModeSwitch() {
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/AXIOM/switch-up.svg")),
			0.f, math::Vec(8.715f, 11.46f));
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/AXIOM/switch-centre.svg")),
			0.f, math::Vec(8.715f, 10.065f));
		addFrame(window::Svg::load(asset::plugin(pluginInstance, "res/AXIOM/switch-up.svg")),
			static_cast<float>(M_PI), math::Vec(8.715f, 11.46f));
	}
};

struct AxiomLinkSwitch : AxiomSwitch {
	AxiomLinkSwitch() {
		addFrame(loadRotatedSwitch(90.f), 0.f, math::Vec(10.765f, 8.715f));
		addFrame(loadRotatedSwitch(-90.f), 0.f, math::Vec(10.765f, 8.715f));
	}

private:
	static std::shared_ptr<window::Svg> loadRotatedSwitch(float angle) {
		const std::vector<uint8_t> bytes =
			system::readFile(asset::plugin(pluginInstance, "res/AXIOM/switch-up.svg"));
		if (bytes.empty()) {
			WARN("Could not read AXIOM switch artwork");
			return std::shared_ptr<window::Svg>();
		}

		std::string source(bytes.begin(), bytes.end());
		const size_t svgStart = source.find("<svg");
		const size_t openingEnd = svgStart == std::string::npos
			? std::string::npos : source.find('>', svgStart);
		const size_t closingStart = source.rfind("</svg>");
		const size_t viewBoxStart = source.find("viewBox=\"");
		if (svgStart == std::string::npos || openingEnd == std::string::npos
				|| closingStart == std::string::npos
				|| viewBoxStart == std::string::npos || viewBoxStart > openingEnd) {
			WARN("AXIOM switch artwork has an invalid SVG structure");
			return std::shared_ptr<window::Svg>();
		}

		const size_t viewBoxEnd = source.find('"', viewBoxStart + 9);
		if (viewBoxEnd == std::string::npos || viewBoxEnd > openingEnd) {
			WARN("AXIOM switch artwork has an invalid viewBox");
			return std::shared_ptr<window::Svg>();
		}
		source.replace(viewBoxStart + 9, viewBoxEnd - (viewBoxStart + 9),
			"-2.05 2.745 21.53 17.43");
		const size_t updatedOpeningEnd = source.find('>');
		source.insert(updatedOpeningEnd + 1,
			string::f("<g transform=\"rotate(%.0f 8.715 11.46)\">", angle));
		source.insert(source.rfind("</svg>"), "</g>");

		std::shared_ptr<window::Svg> svg = std::make_shared<window::Svg>();
		svg->loadString(source);
		if (!svg->handle) {
			WARN("Could not parse rotated AXIOM switch artwork");
			return std::shared_ptr<window::Svg>();
		}
		return svg;
	}
};

struct AxiomPanel : Widget {
	Axiom* module;

	explicit AxiomPanel(Axiom* module) : module(module) {
		box.size = math::Vec(20.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	}

	void draw(const DrawArgs& args) override {
		const faceplate::Mode mode = faceplate::policy.effectiveMode(
			module ? module->faceplateMode : faceplate::Mode::DEFAULT);
		const bool useBlackoutPanel = faceplate::usesBlackout(mode, settings::preferDarkPanels);
		const char* panelPath = useBlackoutPanel
			? "res/AXIOM/AXIOM-panel-blackout.png" : "res/AXIOM/AXIOM-panel.png";
		std::shared_ptr<window::Image> image =
			APP->window->loadImage(asset::plugin(pluginInstance, panelPath));
		if (!image || image->handle < 0) {
			static bool reported = false;
			if (!reported) {
				WARN("Could not load AXIOM panel artwork");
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

struct AxiomScreen : Widget {
	Axiom* module;
	widget::FramebufferWidget* framebuffer;
	std::uint64_t displayLanes[axiom::kLaneCount] = {};
	std::uint16_t displayStatus = 0;

	AxiomScreen(Axiom* module, widget::FramebufferWidget* framebuffer)
		: module(module), framebuffer(framebuffer) {
		box.size = math::Vec(90.8f, 47.2f);
	}

	void step() override {
		if (module) {
			bool changed = false;
			for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
				const std::uint64_t state =
					module->displayLanes[lane].load(std::memory_order_relaxed);
				if (displayLanes[lane] != state) {
					displayLanes[lane] = state;
					changed = true;
				}
			}
			const std::uint16_t status =
				module->displayStatus.load(std::memory_order_relaxed);
			if (displayStatus != status) {
				displayStatus = status;
				changed = true;
			}
			if (changed && framebuffer) {
				framebuffer->setDirty();
			}
		}
		Widget::step();
	}

	void draw(const DrawArgs& args) override {
		nvgBeginPath(args.vg);
		nvgRect(args.vg, 0.f, 0.f, box.size.x, box.size.y);
		nvgFillColor(args.vg, nvgRGB(6, 8, 8));
		nvgFill(args.vg);

		if (!module) {
			return;
		}

		const NVGcolor ink = nvgRGB(245, 250, 255);
		const float cellWidth = box.size.x / 16.f;
		const float cellHeight = box.size.y / 8.f;
		const float dotSpacingX = cellWidth / 8.f;
		const float dotSpacingY = cellHeight / 8.f;
		const float dotSize = std::max(dotSpacingX, dotSpacingY) * 1.15f;

		auto drawCharacter = [&](int column, int row, char character, bool highlighted) {
			if (column < 0 || column >= 16 || row < 0 || row >= 8) {
				return;
			}
			const DotMatrixGlyph* glyph = dotMatrixGlyph(character);
			if (!glyph) {
				return;
			}

			const float x = column * cellWidth;
			const float y = row * cellHeight;
			if (highlighted) {
				nvgBeginPath(args.vg);
				nvgRect(args.vg, x, y, cellWidth, cellHeight);
				nvgFillColor(args.vg, ink);
				nvgFill(args.vg);
			}

			const float matrixWidth = 4.f * dotSpacingX + dotSize;
			const float matrixHeight = 6.f * dotSpacingY + dotSize;
			const float firstDotX = x + (cellWidth - matrixWidth) * 0.5f + dotSize * 0.5f;
			const float firstDotY = y + (cellHeight - matrixHeight) * 0.5f + dotSize * 0.5f;
			nvgBeginPath(args.vg);
			for (int dotRow = 0; dotRow < 7; ++dotRow) {
				for (int dotColumn = 0; dotColumn < 5; ++dotColumn) {
					if (glyph->rows[dotRow][dotColumn] != '1') {
						continue;
					}
					nvgRect(args.vg,
						firstDotX + dotColumn * dotSpacingX - dotSize * 0.5f,
						firstDotY + dotRow * dotSpacingY - dotSize * 0.5f,
						dotSize,
						dotSize);
				}
			}
			nvgFillColor(args.vg, highlighted ? nvgRGB(6, 8, 8) : ink);
			nvgFill(args.vg);
		};
		auto drawString = [&](int row, int column, const char* text) {
			for (int index = 0; text[index] && column + index < 16; ++index) {
				drawCharacter(column + index, row, text[index], false);
			}
		};
		auto drawValue = [&](int row, int column, int value) {
			char text[4];
			std::snprintf(text, sizeof(text), "%d", value);
			drawString(row, column, text);
		};

		for (int laneIndex = 0; laneIndex < axiom::kLaneCount; ++laneIndex) {
			const std::uint64_t laneDisplay = displayLanes[laneIndex];
			const std::uint16_t pattern = laneDisplay & 0xffffu;
			const int steps = (laneDisplay >> 16) & 0x1f;
			const int hits = (laneDisplay >> 21) & 0x1f;
			const int offset = (laneDisplay >> 26) & 0x1f;
			const int lastStep = ((laneDisplay >> 31) & 0x1f) - 1;
			for (int step = 0; step < steps; ++step) {
				drawCharacter(step, laneIndex,
					(pattern & (std::uint16_t(1) << step)) ? '*' : '-',
					lastStep == step);
			}
			if (steps < axiom::kMaxSteps) {
				drawCharacter(steps, laneIndex, '|', false);
			}

			const int infoRow = laneIndex + axiom::kLaneCount;
			drawValue(infoRow, 0, hits);
			drawCharacter(2, infoRow, '|', false);
			drawValue(infoRow, 3, steps);
			drawCharacter(5, infoRow, '|', false);
			drawValue(infoRow, 6, offset);
			drawCharacter(8, infoRow, '|', false);
		}

		drawString(4, 10, "Mode:");
		const std::uint16_t status = displayStatus;
		const int modePosition = status & 0x3;
		const char* modeLabel = modePosition == static_cast<int>(axiom::Mode::STEPS)
			? "Steps" : modePosition == static_cast<int>(axiom::Mode::SPLIT)
			? "Split" : "Offset";
		drawString(5, 10, modeLabel);
		char tempoLabel[16];
		std::snprintf(tempoLabel, sizeof(tempoLabel), "%dbpm", status >> 2);
		drawString(7, 10, tempoLabel);
	}
};

math::Vec panelPoint(float x, float y) {
	return math::Vec(x * kPanelXScale, y * kPanelYScale);
}

void configureLaneParams(Axiom* module, int lane, int hitParam, int secondaryParam,
		int hitInput, int secondaryInput) {
	LaneHitsParamQuantity* hitsQuantity = module->configParam<LaneHitsParamQuantity>(
		hitParam, 0.f, 1.f, 1.f / 17.f, string::f("Lane %d Hits", lane + 1));
	hitsQuantity->lane = lane;
	LaneSecondaryParamQuantity* secondaryQuantity =
		module->configParam<LaneSecondaryParamQuantity>(secondaryParam,
			0.f, 1.f, lane == 0 ? 1.f : 0.f,
			string::f("Lane %d Steps", lane + 1));
	secondaryQuantity->lane = lane;
	module->configInput(hitInput, string::f("Lane %d hits CV", lane + 1));
	module->configInput(secondaryInput, string::f("Lane %d steps / offset CV", lane + 1));
}

} // namespace

Axiom::Axiom() {
	config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);

	configParam<RoundedDisplayParamQuantity>(
		CLOCK_PARAM, 20.f, 240.f, 120.f, "Clock", "BPM");
	configSwitch(MODE_PARAM, 0.f, 2.f, 1.f, "Mode", {"Steps", "Split", "Offset"});
	configSwitch(LINK_PARAM, 0.f, 1.f, 1.f, "Link clock", {"Off", "On"});
	configButton(RESET_BUTTON_PARAM, "Reset");

	configInput(RESET_INPUT, "Reset");
	configInput(NEXT_STEP_INPUT, "Next step");
	configOutput(CLOCK_OUTPUT, "Clock");

	configureLaneParams(this, 0, HITS_1_PARAM, SECONDARY_1_PARAM,
		HITS_CV_1_INPUT, SECONDARY_CV_1_INPUT);
	configureLaneParams(this, 1, HITS_2_PARAM, SECONDARY_2_PARAM,
		HITS_CV_2_INPUT, SECONDARY_CV_2_INPUT);
	configureLaneParams(this, 2, HITS_3_PARAM, SECONDARY_3_PARAM,
		HITS_CV_3_INPUT, SECONDARY_CV_3_INPUT);
	configureLaneParams(this, 3, HITS_4_PARAM, SECONDARY_4_PARAM,
		HITS_CV_4_INPUT, SECONDARY_CV_4_INPUT);

	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		configOutput(LANE_1_OUTPUT + lane, string::f("Lane %d trigger", lane + 1));
	}
	publishDisplayState();
}

void Axiom::process(const ProcessArgs& args) {
	tempo = params[CLOCK_PARAM].getValue();
	const int modePosition = std::max(0, std::min(
		static_cast<int>(std::round(params[MODE_PARAM].getValue())), 2));
	mode = static_cast<axiom::Mode>(modePosition);

	axiom::Control hitControls[axiom::kLaneCount];
	axiom::Control secondaryControls[axiom::kLaneCount];
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		const int hitInput = HITS_CV_1_INPUT + lane;
		const int secondaryInput = SECONDARY_CV_1_INPUT + lane;
		hitControls[lane] = {
			params[HITS_1_PARAM + lane].getValue(),
			inputs[hitInput].getVoltage(),
			inputs[hitInput].isConnected()
		};
		secondaryControls[lane] = {
			params[SECONDARY_1_PARAM + lane].getValue(),
			inputs[secondaryInput].getVoltage(),
			inputs[secondaryInput].isConnected()
		};
		lanes[lane].configure(axiom::settingsForLane(mode, lane,
			hitControls, secondaryControls));
	}

	const bool reset = resetInputTrigger.process(inputs[RESET_INPUT].getVoltage())
		|| resetButtonTrigger.process(params[RESET_BUTTON_PARAM].getValue());
	if (reset) {
		resetSequencer();
	}

	const float clockPeriod = 15.f / std::max(tempo, 1.f);
	clockPhase += args.sampleTime;
	const bool clockTick = clockPhase >= clockPeriod;
	if (clockTick) {
		clockPhase -= clockPeriod;
		clockPulse.trigger(kTriggerLength);
		clockLightPulse.trigger(kLightLength);
	}

	const bool externalTick = nextStepTrigger.process(inputs[NEXT_STEP_INPUT].getVoltage());
	if (externalTick || (clockTick && params[LINK_PARAM].getValue() >= 0.5f)) {
		advanceSequencer();
	}

	const bool clockHigh = clockPulse.process(args.sampleTime);
	outputs[CLOCK_OUTPUT].setVoltage(clockHigh ? kTriggerVoltage : 0.f);
	const bool clockLightHigh = clockLightPulse.process(args.sampleTime);

	bool laneLightHigh[axiom::kLaneCount];
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		const bool high = lanePulses[lane].process(args.sampleTime);
		outputs[LANE_1_OUTPUT + lane].setVoltage(high ? kTriggerVoltage : 0.f);
		laneLightHigh[lane] = laneLightPulses[lane].process(args.sampleTime);
	}

	visualRefreshTimer += args.sampleTime;
	if (visualRefreshTimer >= kVisualRefreshInterval) {
		const float visualDelta = visualRefreshTimer;
		visualRefreshTimer = 0.f;
		lights[CLOCK_LIGHT].setBrightnessSmooth(clockLightHigh ? 1.f : 0.f, visualDelta);
		for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
			lights[LANE_1_LIGHT + lane].setBrightnessSmooth(
				laneLightHigh[lane] ? 1.f : 0.f, visualDelta);
		}
		publishDisplayState();
	}
}

void Axiom::publishDisplayState() {
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		displayLanes[lane].store(encodeLaneDisplay(lanes[lane]), std::memory_order_relaxed);
	}
	const std::uint16_t status = static_cast<std::uint16_t>(
		(static_cast<int>(mode) & 0x3) | (static_cast<int>(std::round(tempo)) << 2));
	displayStatus.store(status, std::memory_order_relaxed);
}

void Axiom::resetSequencer() {
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		lanes[lane].reset();
	}
}

void Axiom::advanceSequencer() {
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		if (lanes[lane].advance()) {
			lanePulses[lane].trigger(kTriggerLength);
			laneLightPulses[lane].trigger(kLightLength);
		}
	}
}

json_t* Axiom::dataToJson() {
	json_t* rootJ = json_object();
	json_object_set_new(rootJ, "faceplate", json_string(faceplate::modeName(faceplateMode)));
	return rootJ;
}

void Axiom::dataFromJson(json_t* rootJ) {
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

AxiomWidget::AxiomWidget(Axiom* module) {
	setModule(module);
	box.size = math::Vec(20.f * RACK_GRID_WIDTH, RACK_GRID_HEIGHT);
	addChild(new AxiomPanel(module));
	const math::Vec screwPositions[] = {
		panelPoint(85.f, 35.f), panelPoint(1065.f, 35.f),
		panelPoint(85.f, 1423.f), panelPoint(1065.f, 1423.f)
	};
	for (const math::Vec& position : screwPositions) {
		addChild(createWidgetCentered<MediumScrew>(position));
	}

	widget::FramebufferWidget* screenFrame = new widget::FramebufferWidget;
	screenFrame->box.pos = panelPoint(401.f, 199.f);
	screenFrame->box.size = math::Vec(90.8f, 47.2f);
	AxiomScreen* screen = new AxiomScreen(module, screenFrame);
	screenFrame->addChild(screen);
	addChild(screenFrame);

	addParam(createParamCentered<AxiomModeSwitch>(
		panelPoint(115.f, 243.f), module, Axiom::MODE_PARAM));
	addParam(createParamCentered<AxiomLargeKnob>(
		panelPoint(909.f, 243.f), module, Axiom::CLOCK_PARAM));
	addParam(createParamCentered<AxiomLinkSwitch>(
		panelPoint(795.f, 583.f), module, Axiom::LINK_PARAM));
	addParam(createParamCentered<componentlibrary::TL1105>(
		panelPoint(285.f, 413.f), module, Axiom::RESET_BUTTON_PARAM));

	addInput(createInputCentered<PanelPortWidget>(
		panelPoint(115.f, 413.f), module, Axiom::RESET_INPUT));
	addInput(createInputCentered<PanelPortWidget>(
		panelPoint(115.f, 583.f), module, Axiom::NEXT_STEP_INPUT));
	addOutput(createOutputCentered<PanelPortWidget>(
		panelPoint(909.f, 413.f), module, Axiom::CLOCK_OUTPUT));
	addChild(createLightCentered<componentlibrary::SmallLight<componentlibrary::RedLight>>(
		panelPoint(1057.f, 414.f), module, Axiom::CLOCK_LIGHT));

	const float laneY[axiom::kLaneCount] = {753.f, 923.f, 1093.f, 1264.f};
	for (int lane = 0; lane < axiom::kLaneCount; ++lane) {
		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(115.f, laneY[lane]), module, Axiom::HITS_CV_1_INPUT + lane));
		addParam(createParamCentered<AxiomSmallKnob>(
			panelPoint(285.f, laneY[lane]), module, Axiom::HITS_1_PARAM + lane));
		addInput(createInputCentered<PanelPortWidget>(
			panelPoint(513.f, laneY[lane]), module, Axiom::SECONDARY_CV_1_INPUT + lane));
		addParam(createParamCentered<AxiomSmallKnob>(
			panelPoint(682.f, laneY[lane]), module, Axiom::SECONDARY_1_PARAM + lane));
		addOutput(createOutputCentered<PanelPortWidget>(
			panelPoint(909.f, laneY[lane]), module, Axiom::LANE_1_OUTPUT + lane));
		addChild(createLightCentered<componentlibrary::SmallLight<componentlibrary::RedLight>>(
			panelPoint(1056.f, laneY[lane]), module, Axiom::LANE_1_LIGHT + lane));
	}
}

void AxiomWidget::appendContextMenu(Menu* menu) {
	menu->addChild(new MenuSeparator);
	menu->addChild(createMenuLabel("Faceplate"));
	Axiom* axiomModule = dynamic_cast<Axiom*>(module);
	if (!axiomModule) {
		return;
	}
	menu->addChild(createCheckMenuItem("Default", "",
		[axiomModule]() { return faceplate::policy.effectiveMode(axiomModule->faceplateMode) == faceplate::Mode::DEFAULT; },
		[axiomModule]() { faceplate::policy.chooseMode(axiomModule->faceplateMode, faceplate::Mode::DEFAULT); }));
	menu->addChild(createCheckMenuItem("Classic", "",
		[axiomModule]() { return faceplate::policy.effectiveMode(axiomModule->faceplateMode) == faceplate::Mode::CLASSIC; },
		[axiomModule]() { faceplate::policy.chooseMode(axiomModule->faceplateMode, faceplate::Mode::CLASSIC); }));
	menu->addChild(createCheckMenuItem("Blackout", "",
		[axiomModule]() { return faceplate::policy.effectiveMode(axiomModule->faceplateMode) == faceplate::Mode::BLACKOUT; },
		[axiomModule]() { faceplate::policy.chooseMode(axiomModule->faceplateMode, faceplate::Mode::BLACKOUT); }));
	menu->addChild(new MenuSeparator);
	menu->addChild(createCheckMenuItem("Apply to all Scrapcode modules", "",
		[]() { return faceplate::policy.applyToAllModules; },
		[axiomModule]() {
			faceplate::policy.setApplyToAllModules(
				!faceplate::policy.applyToAllModules, axiomModule->faceplateMode);
		}));
}
