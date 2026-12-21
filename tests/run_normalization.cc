#include "gemc_options.h"
#include <gemc/actions/run/gRunAction.h>
#include <gemc/gbase/gRunContext.h>
#include <gemc/gtouchable/gtouchable.h>
#include <gemc/gphysics/gphysics.h>
#include "G4RunManager.hh"
#include "G4Run.hh"

#include <memory>

class FixedRunDigitizer : public GDynamicDigitization {
public:
	using GDynamicDigitization::GDynamicDigitization;
	bool defineReadoutSpecsImpl() override { return true; }
	CollectionMode collection_mode() const override { return CollectionMode::run; }
	std::vector<std::string> variables_to_normalizeImpl() override { return {"dose"}; }
};

int main(int argc, char* argv[]) {
	auto definitions = gemc::defineOptions();
	definitions.defineSwitch("multiple_runs", "Exercise repeated integrated-output runs");
	definitions.defineSwitch("fixed_conditions", "Use the selected conditions run across local Geant4 runs");
	auto options = std::make_shared<GOptions>(argc, argv, definitions);
	auto manager = std::make_unique<G4RunManager>();
	auto physics = std::make_unique<GPhysics>(options);
	manager->SetUserInitialization(physics->getPhysList());
	auto routines = std::make_shared<gdynamicdigitization::dRoutinesMap>();
	(*routines)["fixed"] = std::make_shared<FixedRunDigitizer>(options);
	(*routines)["fixed"]->set_loggers(options);
	auto context = options->getSwitch("fixed_conditions")
		? std::make_shared<GRunContext>(options->getRequiredScalarInt("run")) : nullptr;
	GRunAction action(options, routines, nullptr, nullptr, context);
	G4UserRunAction* callbacks = &action;
	auto touchable = GTouchable::create(options);
	GHit hit(touchable);
	const bool multiple = options->getSwitch("multiple_runs");
	for (const int number : multiple ? std::vector<int>{11, 12, 11} : std::vector<int>{11}) {
		G4Run run;
		run.SetRunID(number);
		run.SetNumberOfEventToBeProcessed(4);
		callbacks->BeginOfRunAction(&run);
		for (int event = 0; event < 4; ++event) {
			action.increment_run_events_processed();
			auto data = std::make_unique<GDigitizedData>(options, &hit);
			data->includeVariable("dose", multiple ? static_cast<double>(number) : 10.0);
			action.collect_event_data_collections("fixed", std::move(data));
		}
		callbacks->EndOfRunAction(&run);
	}
	return 0;
}
