#include "plugin.hpp"

#include "Axiom.hpp"
#include "Orand.hpp"
#include "Quatt.hpp"
#include "Wonk.hpp"
#include "X.hpp"

Plugin* pluginInstance;

void init(Plugin* plugin) {
	pluginInstance = plugin;
	plugin->addModel(createModel<Axiom, AxiomWidget>("AXIOM"));
	plugin->addModel(createModel<Wonk, WonkWidget>("WONK"));
	plugin->addModel(createModel<Quatt, QuattWidget>("QUATT"));
	plugin->addModel(createModel<XModule, XWidget>("X"));
	plugin->addModel(createModel<Orand, OrandWidget>("ORAND"));
}
