// gstreamer
#include "gstreamerROOTFactory.h"
#include "gstreamerConventions.h"

// Implementation summary:
// Fill one detector true-information ROOT tree for the current event.

bool GstreamerRootFactory::publishEventTrueInfoDataImpl(const std::string&                       detectorName,
														const std::vector<const GTrueInfoData*>& trueInfoData) {
	if (rootfile == nullptr) {
		log->error(gstreamer::ERR_CANTOPENOUTPUT, "GstreamerRootFactory: file is not initialized");
	}

	if (!trueInfoData.empty()) {
		const auto& trueInforDataTree = getOrInstantiateTrueInfoDataTree(detectorName, trueInfoData.front());

		return trueInforDataTree->fillTree(
			trueInfoData, current_event_number, current_thread_id, current_run_number);
	}

	return false;
}

bool GstreamerRootFactory::publishEventGeneratedParticlesImpl(const std::string& bankName,
                                                              const GGeneratedParticleBank& particles) {
	if (rootfile == nullptr) {
		log->error(gstreamer::ERR_CANTOPENOUTPUT, "GstreamerRootFactory: file is not initialized");
	}

	const auto& generatedTree = getOrInstantiateGeneratedParticleTree(bankName, particles);
	return generatedTree->fillTree(particles);
}

bool GstreamerRootFactory::publishEventAncestorsImpl(const GAncestorBank& ancestors) {
	if (rootfile == nullptr) {
		log->error(gstreamer::ERR_CANTOPENOUTPUT, "GstreamerRootFactory: file is not initialized");
	}
	return getOrInstantiateAncestorTree(ancestors)->fillTree(ancestors);
}
