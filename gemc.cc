// geant4
#include "G4RunManagerFactory.hh"
#include "G4VisExecutive.hh"
#include "G4UIterminal.hh"
#include "G4UItcsh.hh"
#include "G4UIQt.hh"
#include "G4TransportationParameters.hh"

// gemc
#include "gemc_options.h"
#include "gemcUtilities.h"
#include "eventDispenser.h"
#include "gphysics.h"
#include "gui.h"
#include "gAnalysisAccumulator.h"
#include "gdetectorConstruction.h"
#include "gaction.h"
#include "gstreamer.h"
#include "gsystem_options.h"
#include "gfield_options.h"
#include <gemc/gbase/gRunContext.h>

// c++
#include <chrono>
#include <cstdlib>
#if defined(__linux__)
#include <cstdio> // IWYU pragma: keep -- std::fflush on the Linux fast-exit path in main()
#endif

int main(int argc, char* argv[]) {

	// Anchor for the optional -print_summary timing report (total wall-clock time).
	const auto program_start = std::chrono::steady_clock::now();

	auto base_schema = gemc::defineOptions();
	base_schema += gemc::collectPluginOptions(argc, argv);
	auto gopts = std::make_shared<GOptions>(argc, argv, base_schema);
	auto log   = std::make_shared<GLogger>(gopts, SFUNCTION_NAME, GENERAL_LOGGER);

	if (gfields::runFieldQueries(gopts)) { return EXIT_SUCCESS; }

	auto gui      = gopts->getSwitch("gui");
	const auto geant4_macro = gopts->getOptionalScalarString("geant4_macro");
	auto nthreads = gemc::get_nthreads(gopts, log);
	auto has_startup_geometry = !gsystem::getSystems(gopts).empty() ||
		!gfields::get_GFieldDefinition(gopts).empty() || geant4_macro.has_value();

	// The Analyzer is a GUI-only service. Batch mode keeps a null pointer and allocates no analysis state.
	auto analysisAccumulator = makeAnalysisAccumulator(gui);

	// createQtApplication returns a QApplication if gui is true
	// otherwise, it returns a QCoreApplication and sets the Geant4 CoutDestination to a GBatch_Session
	auto app = gemc::makeQtApplication(argc, argv, gui, gopts.get());

	// splash screen - nullptr if in batch mode
	auto spash_screen = GSplash::create(gopts, "gemcArchitecture", 0.7);


	// random engine set by options
	const int seed = gemc::start_random_engine(gopts, log);
	auto runContext = std::make_shared<GRunContext>(gopts->getRequiredScalarInt("run"), seed);

	// GUI runs are interactive and short-lived; use the serial run manager to avoid repeatedly
	// starting task workers from the Qt event loop on each Run button click.
	const auto runManagerType = gui ? G4RunManagerType::SerialOnly : G4RunManagerType::Default;

	// init geant4 run manager with then number of threads coming from options. always fails if unavailable
	auto runManager = std::unique_ptr<G4RunManager>(
		G4RunManagerFactory::CreateRunManager(runManagerType, true, nthreads));

	// Pre-load streamer plugins before Geant4 creates worker threads. Sanitized Linux
	// builds can fail late dlopen() calls from workers with static TLS exhaustion.
	// Declaring this after runManager makes it destruct before runManager at shutdown.
	auto preloaded_gstreamer_map = gstreamer::preloadGStreamerPlugins(gopts);

	// must be a raw pointer because geant4 takes ownership
	auto gdetector = new GDetectorConstruction(gopts);
	runManager->SetUserInitialization(gdetector);

	// define new units
	gemc::define_new_gemc_units();

	// starting gphysics, exit immediately if phys list requested
	auto gphysics = new GPhysics(gopts);
	if (gopts->getSwitch("showPhysics")) { return EXIT_SUCCESS; }
	runManager->SetUserInitialization(gphysics->getPhysList());

	// instantiate GActionInitialization and initialize the geant4 kernel
	auto* actions = new GAction(gopts, gdetector->get_digitization_routines_map(), analysisAccumulator,
	                            runContext);
	runManager->SetUserInitialization(actions);
	if (const auto count = actions->fileEventCount()) {
		runContext->file_limit = [count, particles = actions->getSharedParticles()] {
			return particles->empty() ? count : std::nullopt;
		};
	}

	// sets verbosity commands
	auto verbosities = gemc::verbosity_commands(gopts, log);
	gemc::run_manager_commands(gopts, log, verbosities);



	G4double warningE = 10.0 * CLHEP::keV;
	G4double importantE = 1 * CLHEP::GeV;
	G4int numTrials = 30;

	auto transportParams = G4TransportationParameters::Instance();
	transportParams->SetWarningEnergy(warningE);
	transportParams->SetImportantEnergy(importantE);
	transportParams->SetNumberOfTrials(numTrials);



	// G4VisExecutive can take a verbosity argument - see /vis/verbose guidance
	// notice we initialize this in batch mode as well
	auto visManager = new G4VisExecutive("Quiet");
	visManager->Initialize();

	auto geventDispenser = std::make_shared<EventDispenser>(
		gopts, gdetector->get_digitization_routines_map(), analysisAccumulator, runContext);

	auto fileCommands = geventDispenser->guardFileCommands();
	auto app_result = EXIT_SUCCESS;
	auto execute_startup_macro = [&] {
		if (!geant4_macro) { return; }
		geventDispenser->prepareRun(gopts->getRequiredScalarInt("run"));
		gemc::execute_macro(*geant4_macro, log);
	};

	if (gui) {
		// initializing qt session
		spash_screen->message("Starting GUI");
		QCoreApplication::processEvents();

		// Initialize the G4UIQt session before opening its visualization viewer.
		auto* uiQtSession = new G4UIQt(1, argv);
		auto startup_commands = gemc::initial_commands(gopts, log, has_startup_geometry);
		gemc::run_manager_commands(gopts, log, startup_commands);
		geventDispenser->prepareConfiguredRuns();

		GemcGUI gemcGui(gopts, geventDispenser, gdetector, analysisAccumulator, has_startup_geometry);
		gemcGui.show();
		// Run the user macro last, after the usual starter commands and GUI setup.
		execute_startup_macro();

		spash_screen->finish(&gemcGui);
		app_result = QApplication::exec();

		fileCommands.reset();
		preloaded_gstreamer_map.reset();
		runManager.reset();
		delete uiQtSession;
	}
	else {
		auto* session = new G4UIterminal(new G4UItcsh);
		auto startup_commands = gemc::initial_commands(gopts, log, has_startup_geometry);
		gemc::run_manager_commands(gopts, log, startup_commands);
		geventDispenser->prepareConfiguredRuns();

		// Run the user macro last, before handing control to the interactive terminal.
		execute_startup_macro();

		// start the session if interactive
		if (gopts->getSwitch("i")) { session->SessionStart(); }

		if (!geant4_macro) { geventDispenser->processEvents(); }

		delete session;
	}

	// print_summary is a switch, on by default; disable with -print_summary=false.
	if (gopts->getSwitch("print_summary")) {
		const auto   now     = std::chrono::steady_clock::now();
		const double total_s = std::chrono::duration<double>(now - program_start).count();
		log->info(0, "Timing summary: total simulation time %1 seconds.", total_s);
		if (geventDispenser->beamOnIssued()) {
			const double beam_s     = std::chrono::duration<double>(now - geventDispenser->beamOnStartTime()).count();
			const int    total_n    = geventDispenser->getTotalNumberOfEvents();
			log->info(0, "Timing summary: total time since beamOn was issued %1 seconds.", beam_s);
			if (beam_s > 0.0) {
				const double avg_rate = static_cast<double>(total_n) / beam_s;
				log->info(
					0, "Timing summary: average event rate %1 events / second (%2 events / %3 seconds).",
					avg_rate, total_n, beam_s);
			}
		}
	}

	fileCommands.reset();
	geventDispenser.reset();
	preloaded_gstreamer_map.reset();
	runManager.reset();
	// Avoid explicit G4VisExecutive teardown in batch shutdown. On Linux/Geant4 11.4
	// this can double-free the process-wide G4Colour table during static exit.

	log->info(0, "Simulation completed, arrivederci! ");

#if defined(__linux__)
	if (!gui) {
		std::fflush(nullptr);
		std::_Exit(app_result);
	}
#endif

	return app_result;
}
