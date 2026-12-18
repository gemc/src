// gemc
#include "gparticle_options.h"
#include "gparticle_reader.h"
#include "gPrimaryGeneratorAction.h"

// geant4
#include "G4Event.hh"

#include <mutex>

thread_local GParticleEvent GPrimaryGeneratorAction::current_generated_particles;
thread_local GParticleEvent GPrimaryGeneratorAction::current_generated_tracked_particles;
thread_local GParticleRecordEvent GPrimaryGeneratorAction::current_generated_particle_records;
thread_local GParticleRecordEvent GPrimaryGeneratorAction::current_generated_tracked_particle_records;

namespace {
GParticleRecord make_particle_record(const GparticleRuntimeRecord& particle) {
	return {
		particle.name,
		particle.pid,
		particle.type,
		1,
		particle.p,
		particle.theta,
		particle.phi,
		particle.vertex.x(),
		particle.vertex.y(),
		particle.vertex.z()
	};
}

void append_runtime_records(GParticleRecordEvent& records,
                            const std::vector<GparticleRuntimeRecord>& runtime_records) {
	for (const auto& runtime_record : runtime_records) {
		records.emplace_back(make_particle_record(runtime_record));
	}
}

void append_untracked_file_records(GParticleRecordEvent& records, const GParticleRecordEvent& source_records) {
	for (const auto& record : source_records) {
		if (record.type != 1) {
			records.emplace_back(record);
		}
	}
}
}

// Build the primary-generator action, load the configured particle definitions,
// and guarantee a valid fallback particle when no explicit configuration is present.
GPrimaryGeneratorAction::GPrimaryGeneratorAction(std::shared_ptr<GOptions> gopts) :
	GBase(gopts, GPRIMARYGENERATORACTION_LOGGER),
	gparticleGun(std::make_unique<G4ParticleGun>()),
	gparticles(std::make_shared<std::vector<GparticlePtr>>(
	    gparticle::getGParticlesFromOption(gopts, log))) {
	gparticleFileEvents          = gparticle::getGParticleEventsFromSources(gopts, log);
	allGparticleFileRecordEvents = gparticle::getGParticleRecordEventsFromSources(gopts, log);

	if (gparticles->empty() && allGparticleFileRecordEvents.empty()) {
		auto default_particle = Gparticle::create_default_gparticle(log);
		log->info(1, "No gparticle was defined. Creating default:%1", *default_particle);
		gparticles->emplace_back(default_particle);
	}
}

GPrimaryGeneratorAction::GPrimaryGeneratorAction(std::shared_ptr<GOptions> gopts,
                                                 std::shared_ptr<std::vector<GparticlePtr>> particles) :
	GBase(gopts, GPRIMARYGENERATORACTION_LOGGER),
	gparticleGun(std::make_unique<G4ParticleGun>()),
	gparticles(std::move(particles)) {
	gparticleFileEvents          = gparticle::getGParticleEventsFromSources(gopts, log);
	allGparticleFileRecordEvents = gparticle::getGParticleRecordEventsFromSources(gopts, log);

	// Workers construct their generators concurrently with the same GUI particle list.
	if (allGparticleFileRecordEvents.empty()) {
		static std::mutex default_particle_mutex;
		const std::lock_guard lock(default_particle_mutex);
		if (gparticles->empty()) {
			auto default_particle = Gparticle::create_default_gparticle(log);
			log->info(1, "No gparticle was defined. Creating default:%1", *default_particle);
			gparticles->emplace_back(default_particle);
		}
	}
}


// For each configured particle definition, configure the shared particle gun and
// inject the corresponding primary information into the current event.
void GPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent) {
	current_generated_particles.clear();
	current_generated_tracked_particles.clear();
	current_generated_particle_records.clear();
	current_generated_tracked_particle_records.clear();

	current_generated_particles.insert(current_generated_particles.end(), gparticles->begin(), gparticles->end());
	current_generated_tracked_particles.insert(current_generated_tracked_particles.end(),
	                                           gparticles->begin(),
	                                           gparticles->end());

	const auto event_id = anEvent->GetEventID();
	if (event_id >= 0 && static_cast<size_t>(event_id) < allGparticleFileRecordEvents.size()) {
		const auto& event_particles = allGparticleFileRecordEvents[static_cast<size_t>(event_id)];
		append_untracked_file_records(current_generated_particle_records, event_particles);
	}
	if (event_id >= 0 && static_cast<size_t>(event_id) < gparticleFileEvents.size()) {
		const auto& event_particles = gparticleFileEvents[static_cast<size_t>(event_id)];
		current_generated_tracked_particles.insert(current_generated_tracked_particles.end(),
		                                           event_particles.begin(),
		                                           event_particles.end());
	}

	for (const auto& gparticle : *gparticles) {
		if (gparticle != nullptr) {
			const auto runtime_records = gparticle->shootParticle(gparticleGun.get(), anEvent);
			append_runtime_records(current_generated_particle_records, runtime_records);
			append_runtime_records(current_generated_tracked_particle_records, runtime_records);
		}
	}

	if (event_id >= 0 && static_cast<size_t>(event_id) < gparticleFileEvents.size()) {
		log->info(
			2, "Generating gparticlefile event %1 with %2 propagated particles", event_id,
			gparticleFileEvents[static_cast<size_t>(event_id)].size());

		for (const auto& gparticle : gparticleFileEvents[static_cast<size_t>(event_id)]) {
			if (gparticle != nullptr) {
				const auto runtime_records = gparticle->shootParticle(gparticleGun.get(), anEvent);
				append_runtime_records(current_generated_particle_records, runtime_records);
				append_runtime_records(current_generated_tracked_particle_records, runtime_records);
			}
		}
	}
}

const GParticleEvent& GPrimaryGeneratorAction::currentGeneratedParticles() {
	return current_generated_particles;
}

const GParticleEvent& GPrimaryGeneratorAction::currentGeneratedTrackedParticles() {
	return current_generated_tracked_particles;
}

const GParticleRecordEvent& GPrimaryGeneratorAction::currentGeneratedParticleRecords() {
	return current_generated_particle_records;
}

const GParticleRecordEvent& GPrimaryGeneratorAction::currentGeneratedTrackedParticleRecords() {
	return current_generated_tracked_particle_records;
}
