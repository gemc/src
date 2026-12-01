// gstreamer
#include "gstreamerCSVFactory.h"
#include "gstreamerConventions.h"

// Implementation summary:
// Flatten event-level digitized detector data into one CSV row per hit.

bool GstreamerCsvFactory::publishEventDigitizedDataImpl(const std::string&                        detectorName,
                                                        const std::vector<const GDigitizedData*>& digitizedData) {
	if (!ofile_digitized.is_open()) {
		log->error(
			gstreamer::ERR_CANTOPENOUTPUT, "%1Error: can't access %2", SFUNCTION_NAME, filename_digitized());
	}

	// Emit the header row from the first non-empty detector collection so column names
	// reflect the actual observable schema.
	if (!is_first_event_with_digidata) {
		if (digitizedData.size() > 0) {
			ofile_digitized << "evn, run, timestamp, thread_id, detector, ";
			auto first_hit = digitizedData[0];

			const auto& imap = first_hit->getIntObservablesMap(0);
			const auto& dmap = first_hit->getDblObservablesMap(0);

			size_t total = dmap.size();
			size_t i     = 0;

			log->debug(NORMAL, "%1Writing header for run %2 with %3 variables", SFUNCTION_NAME, runId, total);

			for (const auto& [name, value] : getIdentityMap(first_hit->getIdentity())) { ofile_digitized << name << ", "; }
			for (const auto& [name, value] : imap) { ofile_digitized << name << ", "; }
			for (const auto& [name, value] : dmap) {
				ofile_digitized << name;
				if (++i < total) ofile_digitized << ", ";
			}

			ofile_digitized << "\n";

			is_first_event_with_digidata = true;
		}
	}

	// Write one row per digitized hit.
	if (is_first_event_with_digidata) {
		for (auto digi_hit : digitizedData) {
			const auto& imap = digi_hit->getIntObservablesMap(0);
			const auto& dmap = digi_hit->getDblObservablesMap(0);

			size_t total = dmap.size();
			size_t i     = 0;

			ofile_digitized << event_number << ", " << runId << ", " << timestamp << ", "
			                << thread_id << ", " << detectorName << ", ";

			for (const auto& [name, value] : getIdentityMap(digi_hit->getIdentity())) { ofile_digitized << value << ", "; }
			for (const auto& [variableName, value] : imap) { ofile_digitized << value << ", "; }
			for (const auto& [variableName, value] : dmap) {
				ofile_digitized << value;
				if (++i < total) ofile_digitized << ", ";
			}
			ofile_digitized << "\n";
		}
	}

	return true;
}