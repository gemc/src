// gstreamer
#include "gstreamerCSVFactory.h"
#include "gstreamerConventions.h"

// Implementation summary:
// Manage the lifetime of the two CSV streams used by the plugin.

bool GstreamerCsvFactory::openConnection() {
	// Both streams must be open for the CSV backend to operate correctly.
	if (ofile_true_info.is_open() && ofile_digitized.is_open() &&
	    ofile_generated.is_open() && ofile_generated_tracked.is_open()) {
		return true;
	}

	if (!ofile_true_info.is_open()) {
		ofile_true_info.clear();
		ofile_true_info.open(filename_true_info(), std::ios::out | std::ios::trunc);

		if (!ofile_true_info.is_open() || !ofile_true_info) {
			log->error(
				gstreamer::ERR_CANTOPENOUTPUT, "%1 could not open file %2", SFUNCTION_NAME,
				filename_true_info());
		}

		log->info(1, "%1GstreamerCsvFactory: opened file %2", SFUNCTION_NAME, filename_true_info());
	}

	if (!ofile_digitized.is_open()) {
		ofile_digitized.clear();
		ofile_digitized.open(filename_digitized(), std::ios::out | std::ios::trunc);

		if (!ofile_digitized.is_open() || !ofile_digitized) {
			log->error(
				gstreamer::ERR_CANTOPENOUTPUT, "%1 could not open file %2", SFUNCTION_NAME,
				filename_digitized());
		}

		log->info(1, "%1GstreamerCsvFactory: opened file %2", SFUNCTION_NAME, filename_digitized());
	}

	if (!ofile_generated.is_open()) {
		ofile_generated.clear();
		ofile_generated.open(filename_generated(), std::ios::out | std::ios::trunc);
		if (!ofile_generated.is_open() || !ofile_generated) {
			log->error(
				gstreamer::ERR_CANTOPENOUTPUT, "%1 could not open file %2", SFUNCTION_NAME,
				filename_generated());
		}
		ofile_generated << "evn, run, timestamp, thread_id, bank, name, pid, type, multiplicity, "
		                   "p, theta, phi, vx, vy, vz\n";
		log->info(1, "%1GstreamerCsvFactory: opened file %2", SFUNCTION_NAME, filename_generated());
	}

	if (!ofile_generated_tracked.is_open()) {
		ofile_generated_tracked.clear();
		ofile_generated_tracked.open(filename_generated_tracked(), std::ios::out | std::ios::trunc);
		if (!ofile_generated_tracked.is_open() || !ofile_generated_tracked) {
			log->error(
				gstreamer::ERR_CANTOPENOUTPUT, "%1 could not open file %2", SFUNCTION_NAME,
				filename_generated_tracked());
		}
		ofile_generated_tracked << "evn, run, timestamp, thread_id, bank, name, pid, type, multiplicity, "
		                   "p, theta, phi, vx, vy, vz\n";
		log->info(1, "%1GstreamerCsvFactory: opened file %2", SFUNCTION_NAME, filename_generated_tracked());
	}

	return true;
}

bool GstreamerCsvFactory::closeConnectionImpl() {
	// The public closeConnection() wrapper already flushes buffered events before this method runs.
	const bool had_ancestor_stream = ofile_ancestors.is_open();

	if (ofile_true_info.is_open()) ofile_true_info.close();
	if (ofile_digitized.is_open()) ofile_digitized.close();
	if (ofile_generated.is_open()) ofile_generated.close();
	if (ofile_generated_tracked.is_open()) ofile_generated_tracked.close();
	if (ofile_ancestors.is_open()) ofile_ancestors.close();

	if (ofile_true_info.is_open()) {
		log->error(
			gstreamer::ERR_CANTCLOSEOUTPUT, "%1 could not close file %2", SFUNCTION_NAME, filename_true_info());
	}
	if (ofile_digitized.is_open()) {
		log->error(
			gstreamer::ERR_CANTCLOSEOUTPUT, "%1 could not close file %2", SFUNCTION_NAME, filename_digitized());
	}
	if (ofile_generated.is_open()) {
		log->error(
			gstreamer::ERR_CANTCLOSEOUTPUT, "%1 could not close file %2", SFUNCTION_NAME, filename_generated());
	}
	if (ofile_generated_tracked.is_open()) {
		log->error(
			gstreamer::ERR_CANTCLOSEOUTPUT, "%1 could not close file %2", SFUNCTION_NAME,
			filename_generated_tracked());
	}
	if (ofile_ancestors.is_open()) {
		log->error(
			gstreamer::ERR_CANTCLOSEOUTPUT, "%1 could not close file %2", SFUNCTION_NAME, filename_ancestors());
	}

	log->info(1, "%1GstreamerCsvFactory: closed file %2", SFUNCTION_NAME, filename_true_info());
	log->info(1, "%1GstreamerCsvFactory: closed file %2", SFUNCTION_NAME, filename_digitized());
	log->info(1, "%1GstreamerCsvFactory: closed file %2", SFUNCTION_NAME, filename_generated());
	log->info(1, "%1GstreamerCsvFactory: closed file %2", SFUNCTION_NAME, filename_generated_tracked());
	if (had_ancestor_stream) {
		log->info(1, "%1GstreamerCsvFactory: closed file %2", SFUNCTION_NAME, filename_ancestors());
	}

	return true;
}

std::ofstream& GstreamerCsvFactory::generated_stream_for_bank(const std::string& bankName) {
	return bankName == "generated_tracked" ? ofile_generated_tracked : ofile_generated;
}

bool GstreamerCsvFactory::publishEventGeneratedParticlesImpl(const std::string& bankName,
                                                             const GGeneratedParticleBank& particles) {
	auto& stream = generated_stream_for_bank(bankName);
	if (!stream.is_open()) {
		log->error(gstreamer::ERR_CANTOPENOUTPUT, "%1Error: can't access generated CSV stream", SFUNCTION_NAME);
	}

	for (const auto& particle : particles) {
		stream << event_number << ", " << runId << ", " << timestamp << ", "
		       << thread_id << ", " << bankName << ", "
		       << particle.name << ", "
		       << particle.pid << ", "
		       << particle.type << ", "
		       << particle.multiplicity << ", "
		       << particle.p << ", "
		       << particle.theta << ", "
		       << particle.phi << ", "
		       << particle.vx << ", "
		       << particle.vy << ", "
		       << particle.vz << "\n";
	}

	return true;
}

bool GstreamerCsvFactory::publishEventAncestorsImpl(const GAncestorBank& ancestors) {
	if (!ofile_ancestors.is_open()) {
		ofile_ancestors.open(filename_ancestors(), std::ios::out | std::ios::trunc);
		if (!ofile_ancestors.is_open() || !ofile_ancestors) {
			log->error(
				gstreamer::ERR_CANTOPENOUTPUT, "%1 could not open file %2", SFUNCTION_NAME,
				filename_ancestors());
		}
		ofile_ancestors << "evn, run, timestamp, thread_id, pid, tid, mtid, trackE, px, py, pz, vx, vy, vz\n";
	}

	for (const auto& ancestor : ancestors) {
		ofile_ancestors << event_number << ", " << runId << ", " << timestamp << ", " << thread_id << ", "
		                << ancestor.pid << ", " << ancestor.tid << ", " << ancestor.mtid << ", "
		                << ancestor.trackE << ", " << ancestor.px << ", " << ancestor.py << ", "
		                << ancestor.pz << ", " << ancestor.vx << ", " << ancestor.vy << ", "
		                << ancestor.vz << "\n";
	}
	return true;
}
