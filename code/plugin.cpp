#include "plugin.hpp"
#include "faceplate.hpp"

#include "Axiom.hpp"
#include "Orand.hpp"
#include "Quatt.hpp"
#include "Wonk.hpp"
#include "X.hpp"

Plugin* pluginInstance;
faceplate::Policy faceplate::policy;

json_t* settingsToJson() {
	json_t* rootJ = json_object();
	json_object_set_new(rootJ, "applyToAllModules",
		json_boolean(faceplate::policy.applyToAllModules));
	json_object_set_new(rootJ, "sharedFaceplateMode",
		json_string(faceplate::modeName(faceplate::policy.sharedMode)));
	return rootJ;
}

void settingsFromJson(json_t* rootJ) {
	json_t* applyJ = json_object_get(rootJ, "applyToAllModules");
	if (json_is_boolean(applyJ)) {
		faceplate::policy.applyToAllModules = json_is_true(applyJ);
	}
	json_t* modeJ = json_object_get(rootJ, "sharedFaceplateMode");
	if (json_is_string(modeJ)) {
		faceplate::modeFromName(json_string_value(modeJ), faceplate::policy.sharedMode);
	}
}

void init(Plugin* plugin) {
	pluginInstance = plugin;
	plugin->addModel(createModel<Axiom, AxiomWidget>("AXIOM"));
	plugin->addModel(createModel<Wonk, WonkWidget>("WONK"));
	plugin->addModel(createModel<Quatt, QuattWidget>("QUATT"));
	plugin->addModel(createModel<XModule, XWidget>("X"));
	plugin->addModel(createModel<Orand, OrandWidget>("ORAND"));
}
