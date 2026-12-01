#include "gRootTree.h"
#include "gstreamerConventions.h"

using std::vector;

// Implementation summary:
// Build ROOT TTrees lazily from sample headers or hits, then clear and refill
// vector branches on each fill call.

GRootTree::GRootTree([[maybe_unused]] const std::unique_ptr<GEventHeader>& gevent_header,
					 std::shared_ptr<GLogger>&                             logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree header");

	root_tree =
	    std::make_unique<TTree>(gstreamer::root::EVENTHEADERTREENAME, gstreamer::root::EVENTHEADERTREENAMEDESC);

	// AutoFlush controls when buffered basket data are pushed to disk.
	root_tree->SetAutoFlush(20 * 1024 * 1024);

	// AutoSave periodically writes tree metadata snapshots for recoverability.
	root_tree->SetAutoSave(50 * 1024 * 1024);

	registerVariable("g4localEventNumber", gevent_header->getG4LocalEvn());
	registerVariable("threadID", gevent_header->getThreadID());
	registerVariable("runNumber", gevent_header->getRunNumber());
	registerVariable("timeStamp", gevent_header->getTimeStamp());
}

// fill the GEventHeader tree
bool GRootTree::fillTree(const std::unique_ptr<GEventHeader>& gevent_header) {
	log->info(
		2, "Filling header tree for local event n. %1 threadID %2", gevent_header->getG4LocalEvn(),
		gevent_header->getThreadID());

	// Clear the vectors backing the branches before writing the next entry.
	intVarsMap["g4localEventNumber"].clear();
	intVarsMap["threadID"].clear();
	intVarsMap["runNumber"].clear();
	stringVarsMap["timeStamp"].clear();

	intVarsMap["g4localEventNumber"].emplace_back(gevent_header->getG4LocalEvn());
	intVarsMap["threadID"].emplace_back(gevent_header->getThreadID());
	intVarsMap["runNumber"].emplace_back(gevent_header->getRunNumber());
	stringVarsMap["timeStamp"].emplace_back(gevent_header->getTimeStamp());

	root_tree->Fill();

	return true;
}

// fill the GRunHeader tree
bool GRootTree::fillTree(const std::unique_ptr<GRunHeader>& grun_header) {
	log->info(2, "Filling header tree for run n. %1", grun_header->getRunID());

	// Clear and refill the vectors backing the run-header branches.
	intVarsMap["runID"].clear();
	intVarsMap["runID"].emplace_back(grun_header->getRunID());

	root_tree->Fill();

	return true;
}

GRootTree::GRootTree([[maybe_unused]] const std::unique_ptr<GRunHeader>& grun_header,
					 std::shared_ptr<GLogger>&                           logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree header");

	root_tree =
	    std::make_unique<TTree>(gstreamer::root::RUNHEADERTREENAME, gstreamer::root::RUNHEADERTREENAMEDESC);
	root_tree->SetAutoFlush(20 * 1024 * 1024);
	root_tree->SetAutoSave(50 * 1024 * 1024);

	registerVariable("runID", grun_header->getRunID());
}


// Implementation summary:
// Create a true-information detector tree whose branch schema is inferred
// from the first observed hit.
GRootTree::GRootTree(const std::string&        detectorName,
					 const GTrueInfoData*      gdata,
					 std::shared_ptr<GLogger>& logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree True Info");

	root_tree = std::make_unique<TTree>(detectorName.c_str(), gstreamer::root::TRUEINFOTREENAMEDESC);
	root_tree->SetAutoFlush(20 * 1024 * 1024);
	root_tree->SetAutoSave(50 * 1024 * 1024);

	// add identity vars
	auto identityMap = getIdentityMap(gdata->getIdentity());
	for (auto& [varname, value] : identityMap) { registerVariable(varname, value); }

	for (auto& [varname, value] : gdata->getDoubleVariablesMap()) { registerVariable(varname, value); }
	for (auto& [varname, value] : gdata->getStringVariablesMap()) { registerVariable(varname, value); }
}

GRootTree::GRootTree(const std::string& treeName,
					 [[maybe_unused]] const GGeneratedParticleBank& particles,
					 std::shared_ptr<GLogger>& logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree Generated Particles");

	root_tree = std::make_unique<TTree>(treeName.c_str(), gstreamer::root::GENERATEDTREENAMEDESC);
	root_tree->SetAutoFlush(20 * 1024 * 1024);
	root_tree->SetAutoSave(50 * 1024 * 1024);

	registerVariable("pid", 0);
	registerVariable("type", 0);
	registerVariable("multiplicity", 0);
	registerVariable("p", 0.0);
	registerVariable("theta", 0.0);
	registerVariable("phi", 0.0);
	registerVariable("vx", 0.0);
	registerVariable("vy", 0.0);
	registerVariable("vz", 0.0);
	registerVariable("name", std::string());
}

GRootTree::GRootTree([[maybe_unused]] const GAncestorBank& ancestors,
	                 std::shared_ptr<GLogger>& logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree Ancestors");
	root_tree = std::make_unique<TTree>(gstreamer::root::ANCESTORTREENAME, gstreamer::root::ANCESTORTREENAMEDESC);
	root_tree->SetAutoFlush(20 * 1024 * 1024);
	root_tree->SetAutoSave(50 * 1024 * 1024);

	registerVariable("pid", 0);
	registerVariable("tid", 0);
	registerVariable("mtid", 0);
	registerVariable("trackE", 0.0);
	registerVariable("px", 0.0);
	registerVariable("py", 0.0);
	registerVariable("pz", 0.0);
	registerVariable("vx", 0.0);
	registerVariable("vy", 0.0);
	registerVariable("vz", 0.0);
}


// Implementation summary:
// Create a digitized detector tree whose branch schema is inferred
// from the first observed hit.
GRootTree::GRootTree(const std::string&        detectorName,
					 const GDigitizedData*     gdata,
					 std::shared_ptr<GLogger>& logger) : log(logger) {
	log->debug(CONSTRUCTOR, "GRootTreeROOT tree Digitized Data");

	root_tree = std::make_unique<TTree>(detectorName.c_str(), gstreamer::root::DIGITIZEDTREENAMEDESC);
	root_tree->SetAutoFlush(20 * 1024 * 1024);
	root_tree->SetAutoSave(50 * 1024 * 1024);

	// add identity vars
	auto identityMap = getIdentityMap(gdata->getIdentity());
	for (auto& [varname, value] : identityMap) { registerVariable(varname, value, true); }

	for (auto& [varname, value] : gdata->getIntObservablesMap(0)) {
		registerVariable(varname, value);
	}
	for (auto& [varname, value] : gdata->getDblObservablesMap(0)) { registerVariable(varname, value); }
}


// fill the True Info Tree
bool GRootTree::fillTree(const std::vector<const GTrueInfoData*>& trueInfoData,
                         int event_number, int thread_id, int run_number) {
	// Reset all branch vectors before repopulating them for this detector collection.
	for (auto& [varname, values] : intVarsMap) { values.clear(); }
	for (auto& [varname, values] : doubleVarsMap) { values.clear(); }
	for (auto& [varname, values] : stringVarsMap) { values.clear(); }


	for (auto& dataHits : trueInfoData) {
		// fill identity vars
		auto identityMap = getIdentityMap(dataHits->getIdentity());
		for (auto& [varname, value] : identityMap) {
			intVarsMap[varname].push_back(value);
		}

		for (auto& [varname, value] : dataHits->getDoubleVariablesMap()) { doubleVarsMap[varname].push_back(value); }
		for (auto& [varname, value] : dataHits->getStringVariablesMap()) { stringVarsMap[varname].push_back(value); }
	}

	fillEventIdentity(event_number, thread_id, run_number);
	root_tree->Fill();

	return true;
}

// fill the Digitized Data Tree
bool GRootTree::fillTree(const std::vector<const GDigitizedData*>& digitizedData,
                         int event_number, int thread_id, int run_number) {
	// Reset all branch vectors before repopulating them for this detector collection.
	for (auto& [varname, values] : intVarsMap) { values.clear(); }
	for (auto& [varname, values] : doubleVarsMap) { values.clear(); }
	for (auto& [varname, values] : stringVarsMap) { values.clear(); }


	for (auto& dataHits : digitizedData) {
		// fill identity vars
		auto identityMap = getIdentityMap(dataHits->getIdentity());
		for (auto& [varname, value] : identityMap) {
			intVarsMap[varname].push_back(value);
		}


		for (auto& [varname, value] : dataHits->getIntObservablesMap(0)) { intVarsMap[varname].push_back(value); }
		for (auto& [varname, value] : dataHits->getDblObservablesMap(0)) { doubleVarsMap[varname].push_back(value); }
	}
	fillEventIdentity(event_number, thread_id, run_number);
	root_tree->Fill();

	return true;
}

bool GRootTree::fillTree(const GGeneratedParticleBank& particles) {
	for (auto& [varname, values] : intVarsMap) { values.clear(); }
	for (auto& [varname, values] : doubleVarsMap) { values.clear(); }
	for (auto& [varname, values] : stringVarsMap) { values.clear(); }

	for (const auto& particle : particles) {
		intVarsMap["pid"].push_back(particle.pid);
		intVarsMap["type"].push_back(particle.type);
		intVarsMap["multiplicity"].push_back(particle.multiplicity);
		doubleVarsMap["p"].push_back(particle.p);
		doubleVarsMap["theta"].push_back(particle.theta);
		doubleVarsMap["phi"].push_back(particle.phi);
		doubleVarsMap["vx"].push_back(particle.vx);
		doubleVarsMap["vy"].push_back(particle.vy);
		doubleVarsMap["vz"].push_back(particle.vz);
		stringVarsMap["name"].push_back(particle.name);
	}

	root_tree->Fill();
	return true;
}

bool GRootTree::fillTree(const GAncestorBank& ancestors) {
	for (auto& [varname, values] : intVarsMap) { values.clear(); }
	for (auto& [varname, values] : doubleVarsMap) { values.clear(); }

	for (const auto& ancestor : ancestors) {
		intVarsMap["pid"].push_back(ancestor.pid);
		intVarsMap["tid"].push_back(ancestor.tid);
		intVarsMap["mtid"].push_back(ancestor.mtid);
		doubleVarsMap["trackE"].push_back(ancestor.trackE);
		doubleVarsMap["px"].push_back(ancestor.px);
		doubleVarsMap["py"].push_back(ancestor.py);
		doubleVarsMap["pz"].push_back(ancestor.pz);
		doubleVarsMap["vx"].push_back(ancestor.vx);
		doubleVarsMap["vy"].push_back(ancestor.vy);
		doubleVarsMap["vz"].push_back(ancestor.vz);
	}

	root_tree->Fill();
	return true;
}


// Implementation summary:
// Register one branch and bind it to the appropriate backing vector map.
// The second parameter is used only to select the correct overload.

void GRootTree::registerVariable(const std::string& varname, [[maybe_unused]] int value,
                                 bool can_ignore_duplicates) {
	if (can_ignore_duplicates) {
		root_tree->Branch(varname.c_str(), &intVarsMap[varname]);
	}
	else {
		if (!intVarsMap.contains(varname)) {
			root_tree->Branch(varname.c_str(), &intVarsMap[varname]);
		}
		else {
			log->error(
				gstreamer::ERR_GSTREAMERVARIABLEEXISTS,
				"variable <%1> already registered in the int variable map of tree %2", varname,
				root_tree->GetName());
		}
	}
}

void GRootTree::registerVariable(const std::string& varname, [[maybe_unused]] double value) {
	if (!doubleVarsMap.contains(varname)) {
		root_tree->Branch(varname.c_str(), &doubleVarsMap[varname]);
	}
	else {
		log->error(
			gstreamer::ERR_GSTREAMERVARIABLEEXISTS,
			"variable <%1> already registered in the double variable map of tree %2", varname,
			root_tree->GetName());
	}
}

void GRootTree::registerVariable(const std::string& varname, [[maybe_unused]] const std::string& value) {
	if (!stringVarsMap.contains(varname)) {
		root_tree->Branch(varname.c_str(), &stringVarsMap[varname]);
	}
	else {
		log->error(
			gstreamer::ERR_GSTREAMERVARIABLEEXISTS,
			"variable <%1> already registered in the string variable map of tree %2", varname,
			root_tree->GetName());
	}
}

// Event trees remain sparse; these keys identify the matching header/generated entry.
void GRootTree::fillEventIdentity(int event_number, int thread_id, int run_number) {
	if (event_number < 0) { return; } // Run-integrated trees have no event identity.
	if (!event_identity_registered) {
		for (const auto* key : {"g4localEventNumber", "threadID", "runNumber"}) {
			if (intVarsMap.contains(key) || doubleVarsMap.contains(key) || stringVarsMap.contains(key)) {
				log->error(gstreamer::ERR_PUBLISH_ERROR, "Detector variable %1 conflicts with reserved ROOT event metadata.", key);
			}
			registerVariable(key, 0);
		}
		event_identity_registered = true;
	}
	intVarsMap["g4localEventNumber"] = {event_number};
	intVarsMap["threadID"] = {thread_id};
	intVarsMap["runNumber"] = {run_number};
}
