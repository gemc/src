// gstreamer
#include "gstreamerROOTFactory.h"
#include "gstreamerConventions.h"

// Implementation summary:
// Fill one detector digitized ROOT tree for the current event.

bool GstreamerRootFactory::publishEventDigitizedDataImpl(const std::string&                        detectorName,
														 const std::vector<const GDigitizedData*>& digitizedData) {
	if (rootfile == nullptr) {
		log->error(gstreamer::ERR_CANTOPENOUTPUT, "GstreamerRootFactory: file is not initialized");
	}

	if (!digitizedData.empty()) {
		const auto& digitizedDataTree = getOrInstantiateDigitizedDataTree(detectorName, digitizedData.front());

		return digitizedDataTree->fillTree(
			digitizedData, current_event_number, current_thread_id, current_run_number);
	}

	return false;
}
