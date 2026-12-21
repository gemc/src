// gemc
#include "gparticle_options.h"
#include "gparticle_reader.h"
#include "gparticleConventions.h"
#include "gPrimaryGeneratorAction.h"

// geant4
#include "G4Event.hh"

#include <algorithm>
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
GPrimaryGeneratorAction::GPrimaryGeneratorAction(std::shared_ptr<GOptions> gopts)
	: GPrimaryGeneratorAction(std::move(gopts), nullptr) {}

GPrimaryGeneratorAction::GPrimaryGeneratorAction(std::shared_ptr<GOptions> gopts,
                                                 std::shared_ptr<std::vector<GparticlePtr>> particles,
                                                 std::shared_ptr<const GRunContext> context,
                                                 std::shared_ptr<const GParticleInput> input) :
	GBase(gopts, GPRIMARYGENERATORACTION_LOGGER),
	gparticleGun(std::make_unique<G4ParticleGun>()),
	gparticles(particles ? std::move(particles) : std::make_shared<std::vector<GparticlePtr>>(
	    gparticle::getGParticlesFromOption(gopts, log))),
	run_context(std::move(context)),
	file_input(input ? std::move(input) : gparticle::loadInput(gopts, log)) {
	// Workers construct their generators concurrently with the same GUI particle list.
	if (!file_input) {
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

	const auto event_id = anEvent->GetEventID();
	const auto offset = run_context ? run_context->event_offset.load() : 0;
	const auto file_index = offset + static_cast<std::size_t>(std::max(event_id, 0));
	// Direct callers can bypass the dispenser. Keep a final bounds check without querying Geant4.
	if (file_input && gparticles->empty() && file_index >= file_input->records.size()) {
		log->error(gparticle::ERR_GPARTICLEFILEEXHAUSTED,
		           "File-backed particle input exhausted: %1 available events, "
		           "%2 requested, first unavailable event index %1 (zero-based).",
		           file_input->records.size(), file_index + 1);
	}

	current_generated_particles.insert(current_generated_particles.end(), gparticles->begin(), gparticles->end());
	current_generated_tracked_particles.insert(current_generated_tracked_particles.end(),
	                                           gparticles->begin(),
	                                           gparticles->end());

	if (file_input && event_id >= 0 && file_index < file_input->records.size()) {
		const auto& event_particles = file_input->records[file_index];
		append_untracked_file_records(current_generated_particle_records, event_particles);
	}

	for (const auto& gparticle : *gparticles) {
		if (gparticle != nullptr) {
			const auto runtime_records = gparticle->shootParticle(gparticleGun.get(), anEvent);
			append_runtime_records(current_generated_particle_records, runtime_records);
			append_runtime_records(current_generated_tracked_particle_records, runtime_records);
		}
	}

	if (file_input && event_id >= 0 && file_index < file_input->particles.size()) {
		const auto& particles = file_input->particles[file_index];
		log->info(
			2, "Generating gparticlefile event %1 with %2 propagated particles", file_index,
			particles.size());

		current_generated_tracked_particles.insert(current_generated_tracked_particles.end(),
		                                           particles.begin(), particles.end());
		for (const auto& gparticle : particles) {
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
