// gparticle
#include "gparticle_reader.h"
#include "gparticleConventions.h"
#include "gparticle_options.h"
#include "readers/gparticle_lund_reader.h"

// gemc
#include "gfactory.h"
#include "gutilities.h"

// c++
#include <algorithm>
#include <iterator>

GParticleReader::GParticleReader(const std::shared_ptr<GOptions>& gopts) : GBase(gopts, GPARTICLE_LOGGER) {
}

GParticleEvents GParticleReader::loadParticleEvents(const GParticleSourceDefinition& source,
                                                    const std::shared_ptr<GLogger>& logger,
                                                    [[maybe_unused]] bool propagated_only) {
	GParticleEvents events;
	auto            particles = loadParticles(source, logger);
	if (!particles.empty()) { events.emplace_back(std::move(particles)); }
	return events;
}

GParticleRecordEvents GParticleReader::loadParticleRecordEvents(const GParticleSourceDefinition& source,
                                                                const std::shared_ptr<GLogger>& logger) {
	GParticleRecordEvents events;
	for (const auto& event : loadParticleEvents(source, logger)) {
		GParticleRecordEvent record_event;
		record_event.reserve(event.size());
		for (const auto& particle : event) {
			if (particle == nullptr) { continue; }
			const auto& vertex = particle->getVertex();
			record_event.push_back({
				particle->getName(),
				particle->getPid(),
				particle->getGeneratorType(),
				particle->getMultiplicity(),
				particle->getMomentum(),
				particle->getTheta(),
				particle->getPhi(),
				vertex.x(),
				vertex.y(),
				vertex.z()
			});
		}
		events.emplace_back(std::move(record_event));
	}
	return events;
}

GParticleReader* GParticleReader::instantiate(dlhandle h, std::shared_ptr<GOptions> gopts) {
	if (!h) return nullptr;

	using fptr = GParticleReader* (*)(std::shared_ptr<GOptions>);

	auto sym = dlsym(h, "GParticleReaderFactory");
	if (!sym) return nullptr;

	auto func = reinterpret_cast<fptr>(sym);
	return func(gopts);
}

namespace gparticle {
const std::vector<std::string>& supported_static_reader_formats() {
	static const std::vector<std::string> formats = {"lund"};
	return formats;
}

std::vector<GParticleSourceDefinition> getGParticleSourceDefinitions(const std::shared_ptr<GOptions>& gopts) {
	std::vector<GParticleSourceDefinition> sources;

	if (!gopts->doesOptionExist("gparticlefile")) { return sources; }

	auto source_node = gopts->getOptionNode("gparticlefile");
	if (!source_node || source_node.IsNull() || !source_node.IsSequence()) { return sources; }

	for (auto source_item : source_node) {
		sources.emplace_back(
			gutilities::convertToLowercase(
				gopts->get_required_variable_in_option<std::string>(source_item, "format")),
			gopts->get_required_variable_in_option<std::string>(source_item, "filename")
		);
	}

	return sources;
}

std::vector<GparticlePtr> getGParticlesFromSources(const std::shared_ptr<GOptions>& gopts,
                                                   std::shared_ptr<GLogger>&        logger) {
	std::vector<GparticlePtr> particles;
	for (const auto& event : getGParticleEventsFromSources(gopts, logger)) {
		particles.insert(particles.end(), event.begin(), event.end());
	}
	return particles;
}

namespace {
// Multiple sources overlay their events by index. Keep empty events in both views.
template<class Events>
void mergeEvents(Events& destination, Events&& source) {
	if (destination.empty()) {
		destination = std::move(source);
		return;
	}
	if (destination.size() < source.size()) { destination.resize(source.size()); }
	for (std::size_t i = 0; i < source.size(); ++i) {
		auto& event = destination[i];
		event.insert(event.end(), std::make_move_iterator(source[i].begin()),
		             std::make_move_iterator(source[i].end()));
	}
}

void readSources(const std::shared_ptr<GOptions>& gopts, const std::shared_ptr<GLogger>& logger,
                 const std::vector<GParticleSourceDefinition>& sources, GParticleEvents* particles,
                 GParticleRecordEvents* records, bool propagated_only = true) {
	GManager manager(gopts);

	manager.RegisterObjectFactory<GParticleLundReader>("lund", gopts);

	for (const auto& source : sources) {
		std::shared_ptr<GParticleReader> reader;

		const auto& builtins = supported_static_reader_formats();
		if (std::find(builtins.begin(), builtins.end(), source.format) != builtins.end()) {
			reader = std::shared_ptr<GParticleReader>(manager.CreateObject<GParticleReader>(source.format));
		}
		else {
			reader = manager.LoadAndRegisterObjectFromLibrary<GParticleReader>(source.gparticlePluginName(), gopts);
		}

		if (reader == nullptr) {
			logger->error(
				gparticle::ERR_GPARTICLEREADERNOTFOUND, "Could not create gparticle reader for format <%1>",
				source.format);
			continue;
		}

		GParticleInput input;
		if (auto* lund = dynamic_cast<GParticleLundReader*>(reader.get())) {
			lund->read(source, logger, particles ? &input.particles : nullptr,
			           records ? &input.records : nullptr, propagated_only);
		} else {
			// Preserve the two existing view methods for external reader plugins.
			if (particles) { input.particles = reader->loadParticleEvents(source, logger, propagated_only); }
			if (records) { input.records = reader->loadParticleRecordEvents(source, logger); }
		}
		if (particles) { mergeEvents(*particles, std::move(input.particles)); }
		if (records) { mergeEvents(*records, std::move(input.records)); }
	}
}
}

std::shared_ptr<const GParticleInput> loadInput(const std::shared_ptr<GOptions>& gopts,
                                                const std::shared_ptr<GLogger>& logger) {
	const auto sources = getGParticleSourceDefinitions(gopts);
	if (sources.empty()) { return nullptr; }
	auto input = std::make_shared<GParticleInput>();
	readSources(gopts, logger, sources, &input->particles, &input->records);
	return input;
}

GParticleEvents getGParticleEventsFromSources(const std::shared_ptr<GOptions>& gopts,
                                              std::shared_ptr<GLogger>& logger, bool propagated_only) {
	GParticleEvents events;
	readSources(gopts, logger, getGParticleSourceDefinitions(gopts), &events, nullptr, propagated_only);
	return events;
}

GParticleRecordEvents getGParticleRecordEventsFromSources(const std::shared_ptr<GOptions>& gopts,
                                                          std::shared_ptr<GLogger>& logger) {
	GParticleRecordEvents records;
	readSources(gopts, logger, getGParticleSourceDefinitions(gopts), nullptr, &records);
	return records;
}
}
