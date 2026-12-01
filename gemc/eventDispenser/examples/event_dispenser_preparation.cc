#include <gemc/eventDispenser/eventDispenser.h>
#include <gemc/eventDispenser/eventDispenser_options.h>

#include <stdexcept>
#include <utility>

class ConditionsProbe : public GDynamicDigitization {
public:
	using GDynamicDigitization::GDynamicDigitization;
	bool defineReadoutSpecsImpl() override { return true; }
	bool loadConstantsImpl(int run, const std::string& variation) override {
		constants.emplace_back(run, variation);
		return true;
	}
	bool loadTTImpl(int run, const std::string& variation) override {
		translations.emplace_back(run, variation);
		return true;
	}
	std::vector<std::pair<int, std::string>> constants, translations;
};

int main(int argc, char* argv[]) {
	auto options = std::make_shared<GOptions>(argc, argv, eventDispenser::defineOptions());
	auto routines = std::make_shared<gdynamicdigitization::dRoutinesMap>();
	auto probe = std::make_shared<ConditionsProbe>(options);
	probe->set_loggers(options);
	probe->setDigitizationVariation("probe_variation");
	routines->emplace("probe", probe);
	EventDispenser dispenser(options, routines);
	const auto runs = dispenser.configuredRuns();
	if (runs.empty()) { throw std::runtime_error("No configured run with zero events"); }
	dispenser.prepareConfiguredRuns();
	if (probe->constants.size() != runs.size() || probe->translations != probe->constants) {
		throw std::runtime_error("Every run must load constants and translation tables");
	}
	if (probe->constants.back() != std::make_pair(runs.front(), std::string("probe_variation"))) {
		throw std::runtime_error("First run and per-plugin variation must be ready for transport");
	}
	dispenser.prepareConfiguredRuns();
	dispenser.prepareRun(runs.front());
	if (probe->constants.size() != runs.size()) { throw std::runtime_error("Preparation was repeated"); }
	dispenser.prepareRun(999);
	dispenser.prepareRun(runs.front());
	if (probe->constants.back().first != runs.front()) { throw std::runtime_error("Run return was skipped"); }

	// GUI reload: a replacement plugin must be initialized even when the run number is unchanged.
	auto replacement = std::make_shared<ConditionsProbe>(options);
	replacement->set_loggers(options);
	routines->at("probe") = replacement;
	dispenser.resetRunContext();
	dispenser.prepareConfiguredRuns();
	if (replacement->constants.size() != runs.size()) { throw std::runtime_error("Reload was not prepared"); }
	dispenser.setNumberOfEvents(0);
	if (dispenser.configuredRuns() != std::vector<int>{options->getRequiredScalarInt("run")}) {
		throw std::runtime_error("GUI event count did not restore the default run");
	}
	dispenser.prepareConfiguredRuns();
	if (dispenser.beamOnIssued()) { throw std::runtime_error("Preparation must not dispatch events"); }
}
