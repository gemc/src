#pragma once

namespace eventDispenser {

/**
 * \file eventDispenserConventions.h
 * \brief Event Dispenser module error-code conventions.
 *
 * Error codes in this module are in the 700s.
 */

/**
 * \brief Run-weight file could not be opened/read.
 *
 * Emitted when the user provided a run-weight filename but the file cannot be opened.
 */
inline constexpr int ERR_EVENTDISTRIBUTIONFILENOTFOUND = 701;

inline constexpr int ERR_BEAM_ON = 702;

} // namespace eventDispenser
