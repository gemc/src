// gstreamer
#include "gstreamerROOTFactory.h"

// Implementation summary:
// Emit lightweight lifecycle logs around event publication for the ROOT backend.

bool GstreamerRootFactory::startEventImpl([[maybe_unused]] const std::shared_ptr<GEventDataCollection>& event_data) {
	current_event_number = event_data->getHeader()->getG4LocalEvn();
	current_thread_id = event_data->getHeader()->getThreadID();
	current_run_number = event_data->getHeader()->getRunNumber();
	log->info(2, "Start of event %1 in %2", event_data->getHeader()->getG4LocalEvn(), filename());

	return true;
}


bool GstreamerRootFactory::endEventImpl([[maybe_unused]] const std::shared_ptr<GEventDataCollection>& event_data) {
	log->info(2, "End of event %1 in %2", event_data->getHeader()->getG4LocalEvn(), filename());

	return true;
}
