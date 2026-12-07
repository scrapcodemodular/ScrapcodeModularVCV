SLUG := scrapcode-modular
VERSION := 2.0.18
SOURCES += code/plugin.cpp \
	AXIOM/code/Axiom.cpp \
	WONK/code/Wonk.cpp \
	QUATT/code/Quatt.cpp \
	X/code/X.cpp \
	ORAND/code/Orand.cpp
CXXFLAGS += -Icode -IAXIOM/code -IWONK/code -IQUATT/code -IX/code -IORAND/code
DISTRIBUTABLES += LICENSE.txt \
	res/screw-medium.svg \
	res/AXIOM/AXIOM-panel.png res/AXIOM/AXIOM-panel-blackout.png \
	res/AXIOM/knob-small.svg \
	res/AXIOM/knob-large.svg res/AXIOM/switch-centre.svg \
	res/AXIOM/switch-up.svg \
	res/WONK/WONK-panel.png res/WONK/WONK-panel-blackout.png \
	res/WONK/knob-small.svg \
	res/WONK/knob-large.svg res/WONK/switch-centre.svg \
	res/WONK/switch-up.svg \
	res/QUATT/QUATT-panel.png res/QUATT/QUATT-panel-blackout.png \
	res/QUATT/knob-small.svg \
	res/X/X-panel.png res/X/X-panel-blackout.png \
	res/ORAND/ORAND-panel.png res/ORAND/ORAND-panel-blackout.png

ifneq ($(MAKECMDGOALS),test)
include $(RACK_DIR)/plugin.mk
endif

.PHONY: test
test:
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -Icode code/faceplate_test.cpp -o /tmp/faceplate-test
	/tmp/faceplate-test
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -IAXIOM/code AXIOM/tests/axiom_dsp_test.cpp -o /tmp/axiom-dsp-test
	/tmp/axiom-dsp-test
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -IWONK/code WONK/tests/wonk_dsp_test.cpp -o /tmp/wonk-dsp-test
	/tmp/wonk-dsp-test
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -IQUATT/code QUATT/tests/quatt_dsp_test.cpp -o /tmp/quatt-dsp-test
	/tmp/quatt-dsp-test
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -IX/code X/tests/x_dsp_test.cpp -o /tmp/x-dsp-test
	/tmp/x-dsp-test
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -IORAND/code ORAND/tests/orand_dsp_test.cpp -o /tmp/orand-dsp-test
	/tmp/orand-dsp-test
