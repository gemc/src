#pragma once

#include <atomic>
#include <cstddef>
#include <functional>
#include <optional>

/// EventDispenser publishes these values before beamOn and leaves them unchanged during transport.
struct GRunContext {
	explicit GRunContext(int run, std::optional<int> seed = std::nullopt)
		: job_seed(seed), conditions_run(run) {}

	const std::optional<int> job_seed;
	/// Called only between runs. Inline particles added in the GUI remove the file-only limit.
	std::function<std::optional<std::size_t>()> file_limit;

	std::atomic<int> conditions_run;               ///< Detector conditions selected for the current run.
	std::atomic<std::size_t> event_offset{0};      ///< Input events consumed by earlier runs.
	std::atomic<std::size_t> requested_events{0};  ///< Total events across all runs in this batch.
};
