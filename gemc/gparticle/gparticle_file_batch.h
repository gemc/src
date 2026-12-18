#pragma once

#include <atomic>
#include <cstddef>

/// File event range published by EventDispenser before transport starts.
struct GParticleFileBatch {
	std::atomic<std::size_t> offset{0};
	std::atomic<std::size_t> requested_events{0};
};
