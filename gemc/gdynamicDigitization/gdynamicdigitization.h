#pragma once

#include <gemc/gstreamer/sro/gSROData.h>

#include "greadoutSpecs.h"
#include <gemc/gfactory/gfactory_options.h>

// gemc
#include <gemc/gfactory/gfactory.h>
#include <gemc/gtouchable/gtouchable.h>
#include <gemc/ghit/ghit.h>
#include <gemc/gdata/gDigitizedData.h>
#include <gemc/gdata/gTrueInfoData.h>
#include <gemc/gtranslationTable/gtranslationTable.h>
#include "gdynamicdigitization_options.h"

// c++
#include <utility>
#include <vector>
#include <bitset>
#include <map>
#include <string>
#include <optional>

// geant4
#include "G4Step.hh"

/**
 * \class GTouchableModifiers
 * \brief Helper container for representing touchable “modifier” information.
 *
 * Some digitization routines need to create one or more derived touchables from a single
 * touchable, weighted by occupancy, energy, time, or similar criteria.
 *
 * This helper stores modifier payloads in one of two mutually exclusive representations:
 * - weights-only : flat pairs (id, weight)
 * - weights-and-times : flat triplets (id, weight, time)
 *
 * \note
 * Only one representation is expected to be filled for a given instance.
 */
class GTouchableModifiers {
public:
    /**
     * \brief Constructs the container and declares supported touchable names.
     *
     * Declaring touchable names up-front ensures the internal maps contain keys for all
     * expected touchables.
     *
     * \param touchableNames List of touchable names for which modifiers may be recorded.
     */
    explicit GTouchableModifiers(const std::vector<std::string> &touchableNames);

private:
    /**
     * \brief Map holding flat (id, weight) pairs for each touchable.
     *
     * Layout for one touchable is:
     * \code
     * [id0, weight0, id1, weight1, ...]
     * \endcode
     */
    std::map<std::string, std::vector<double> > modifierWeightsMap;

    /**
     * \brief Map holding flat (id, weight, time) triplets for each touchable.
     *
     * Layout for one touchable is:
     * \code
     * [id0, weight0, time0, id1, weight1, time1, ...]
     * \endcode
     */
    std::map<std::string, std::vector<double> > modifierWeightsAndTimesMap;

public:
    /**
     * \brief Inserts a new (id, weight) pair for the specified touchable.
     *
     * \param touchableName Name of the touchable to modify.
     * \param idValue Identifier value associated with the modifier entry.
     * \param weight Unnormalized weight (caller may later normalize with assignOverallWeight()).
     */
    void insertIdAndWeight(const std::string &touchableName, int idValue, double weight);

    /**
     * \brief Inserts a new (id, weight, time) triplet for the specified touchable.
     *
     * \param touchableName Name of the touchable to modify.
     * \param idValue Identifier value associated with the modifier entry.
     * \param weight Unnormalized weight (caller may later normalize with assignOverallWeight()).
     * \param time Time associated with this modifier entry (time unit follows project conventions).
     */
    void insertIdWeightAndTime(const std::string &touchableName, int idValue, double weight, double time);

    /**
     * \brief Normalizes modifier weights by dividing by a provided total.
     *
     * - For weights-only vectors, normalizes every second element.
     * - For weights-and-times vectors, normalizes the weight element of each triplet.
     *
     * \param touchableName Name of the touchable whose modifiers are to be normalized.
     * \param totalWeight Denominator for normalization (must be non-zero).
     */
    void assignOverallWeight(const std::string &touchableName, double totalWeight);

    /**
     * \brief Returns whether the container currently reports weights-only modifiers.
     *
     * \return true if modifierWeightsMap is non-empty.
     *
     * \note
     * This is a coarse check: it reports whether the map is non-empty, not whether a
     * specific touchable has entries.
     */
    [[nodiscard]] inline bool isWeightsOnly() const { return !modifierWeightsMap.empty(); }

    /**
     * \brief Returns the weights vector for a touchable.
     *
     * \param touchableName Touchable name key.
     * \return A copy of the internal flat vector containing (id, weight) pairs.
     *
     * \warning
     * This function will crash if the key was not declared in the constructor.
     */
    inline std::vector<double> getModifierWeightsVector(const std::string &touchableName) {
        return modifierWeightsMap[touchableName];
    }

    /**
     * \brief Returns the weights-and-times vector for a touchable.
     *
     * \param touchableName Touchable name key.
     * \return A copy of the internal flat vector containing (id, weight, time) triplets.
     *
     * \warning
     * This function will crash if the key was not declared in the constructor.
     */
    inline std::vector<double> getModifierWeightsAndTimeVector(const std::string &touchableName) {
        return modifierWeightsAndTimesMap[touchableName];
    }
};

enum CollectionMode {
    event,
    run,
    frame
};

inline constexpr const char *to_string(CollectionMode mode) {
    switch (mode) {
        case event: return "event";
        case run: return "run";
        case frame: return "frame";
    }
    return "unknown";
}

/**
 * \class GDynamicDigitization
 * \brief Abstract base class for dynamically loaded digitization plugins.
 *
 * Plugins typically implement:
 * - \ref GDynamicDigitization::defineReadoutSpecs "defineReadoutSpecs()"
 * - \ref GDynamicDigitization::digitizeHit "digitizeHit()"
 *
 * They may additionally override:
 * - \ref GDynamicDigitization::processStepTime "processStepTime()"
 * - \ref GDynamicDigitization::processTouchable "processTouchable()"
 * - \ref GDynamicDigitization::collectTrueInformation "collectTrueInformation()"
 * - \ref GDynamicDigitization::loadConstants "loadConstants()"
 * - \ref GDynamicDigitization::loadTT "loadTT()"
 *
 */
class GDynamicDigitization : public GBase<GDynamicDigitization> {
public:
    /**
     * \brief Constructs the digitization base object.
     *
     * \param g Options used by this plugin instance.
     */
    explicit GDynamicDigitization(const std::shared_ptr<GOptions> &g) : GBase(g, GDIGITIZATION_LOGGER) {
        recordZeroEdep = g->getSwitch("recordZeroEdep");
    }

    /// Virtual destructor.
    ~GDynamicDigitization() override = default;

    [[nodiscard]] virtual CollectionMode collection_mode() const { return CollectionMode::event; }

    /**
     * \brief Computes the time associated with a simulation step for electronics binning.
     *
     * This wrapper logs, checks that options are configured, and delegates to
     * processStepTimeImpl().
     *
     * \param gTouchID Touchable associated with the current step.
     * \param thisStep Pointer to the current \c G4Step.
     * \return Time value used for electronics time binning (unit follows project conventions).
     */
    [[nodiscard]] double processStepTime(const std::shared_ptr<GTouchable> &gTouchID,
                                         [[maybe_unused]] G4Step *thisStep) {
        check_if_log_defined();
        log->debug(NORMAL, "%1", FUNCTION_NAME);
        return processStepTimeImpl(gTouchID, thisStep);
    }

    /**
     * \brief Implementation hook for step time computation.
     *
     * Default behavior returns the post-step global time from \c G4Step.
     *
     * \param gTouchID Touchable associated with the current step.
     * \param thisStep Pointer to the current \c G4Step.
     * \return Time value used for electronics time binning.
     */
    [[nodiscard]] virtual double processStepTimeImpl(const std::shared_ptr<GTouchable> &gTouchID,
                                                     [[maybe_unused]] G4Step *thisStep);

    [[nodiscard]] std::vector<std::string> variables_to_normalize() {
        check_if_log_defined();

        log->debug(NORMAL, "%1", FUNCTION_NAME);

        return variables_to_normalizeImpl();
    }


    [[nodiscard]] virtual std::vector<std::string> variables_to_normalizeImpl() {
        std::vector<std::string> variables;
        return variables;
    }


    /**
     * \brief Processes a touchable based on the current step and readout specs.
     *
     * The default behavior bins the step time into an electronics time-cell index using
     * readoutSpecs->timeCellIndex(). If the index changes relative to the current touchable,
     * a second touchable instance is created.
     *
     * \param gtouchable Input touchable for this step.
     * \param thisStep Pointer to the current \c G4Step.
     * \return One or more touchables representing the time-binned view of the input.
     */
    [[nodiscard]] std::vector<std::shared_ptr<GTouchable> > processTouchable(
        std::shared_ptr<GTouchable> gtouchable, G4Step *thisStep) {
        check_if_log_defined();
        log->debug(NORMAL, "%1", FUNCTION_NAME);
        return processTouchableImpl(std::move(gtouchable), thisStep);
    }

    /**
     * \brief Implementation hook for touchable processing.
     *
     * \param gtouchable Input touchable for this step.
     * \param thisStep Pointer to the current \c G4Step.
     * \return One or more touchables representing the time-binned view of the input.
     */
    [[nodiscard]] virtual std::vector<std::shared_ptr<GTouchable> > processTouchableImpl(
        std::shared_ptr<GTouchable> gtouchable, G4Step *thisStep);

    /**
     * \brief Applies touchable modifiers.
     *
     * Wrapper that logs/checks and delegates to processGTouchableModifiersImpl().
     * Example use: energy-sharing
     *
     * \param gTouchID Input touchable to modify.
     * \param gmods Modifier container describing how to modify touchables.
     * \return A vector of modified touchables (possibly empty).
     */
    [[nodiscard]] std::vector<std::shared_ptr<GTouchable> > processGTouchableModifiers(
        const std::shared_ptr<GTouchable> &gTouchID, const GTouchableModifiers &gmods) {
        check_if_log_defined();
        log->debug(NORMAL, "%1", FUNCTION_NAME);
        return processGTouchableModifiersImpl(gTouchID, gmods);
    }

    /**
     * \brief Implementation hook for touchable modifier application.
     *
     * Default implementation returns an empty vector (no modifiers applied).
     *
     * \param gTouchID Input touchable.
     * \param gmods Modifier container.
     * \return Modified touchables (default: empty).
     */
    virtual std::vector<std::shared_ptr<GTouchable> > processGTouchableModifiersImpl(
        [[maybe_unused]] const std::shared_ptr<GTouchable> &gTouchID,
        [[maybe_unused]] const GTouchableModifiers &gmods);

    /**
     * \brief Collects standardized “true hit information” into a GTrueInfoData record.
     *
     * Wrapper that logs/checks and delegates to collectTrueInformationImpl().
     *
     * \param ghit Input hit from the sensitive detector.
     * \param hitn Sequential hit index.
     * \return Newly created true-information record.
     */
    [[nodiscard]] std::unique_ptr<GTrueInfoData> collectTrueInformation(GHit *ghit, size_t hitn) {
        check_if_log_defined();
        log->info(
            2, "GDynamicDigitization::collect true information for hit number %1 with size %2 steps", hitn,
            ghit->nsteps());
        return collectTrueInformationImpl(ghit, hitn);
    }

    /**
     * \brief Implementation hook for true-information collection.
     *
     * \param ghit Input hit.
     * \param hitn Sequential hit index.
     * \return Newly created true-information record.
     */
    [[nodiscard]] virtual std::unique_ptr<GTrueInfoData> collectTrueInformationImpl(GHit *ghit, size_t hitn);

    /**
     * \brief Digitizes a hit into a GDigitizedData record.
     *
     * Wrapper that logs/checks and delegates to digitizeHitImpl().
     *
     * \param ghit Input hit from the sensitive detector.
     * \param hitn Sequential hit index.
     * \return Newly created digitized record (or nullptr if not implemented).
     */
    [[nodiscard]] std::unique_ptr<GDigitizedData> digitizeHit(GHit *ghit, [[maybe_unused]] size_t hitn) {
        check_if_log_defined();
        log->info(2, "GDynamicDigitization::digitize  hit number %1 with size %2 steps", hitn, ghit->nsteps());
        return digitizeHitImpl(ghit, hitn);
    }

    /**
     * \brief Implementation hook for hit digitization.
     *
     * Default implementation returns nullptr to indicate "not implemented".
     *
     * \param ghit Input hit.
     * \param hitn Sequential hit index.
     * \return Newly created digitized record, or nullptr.
     */
    [[nodiscard]] virtual std::unique_ptr<GDigitizedData> digitizeHitImpl(
        [[maybe_unused]] GHit *ghit, [[maybe_unused]] size_t hitn) { return nullptr; }

    /**
     * Produce owned SRO payloads on the simulation worker, independently of ordinary event digitization.
     * Called only when SRO is enabled and this detector is not suppressed by no_digitized. Emit zero or
     * more contributions immediately; the action supplies event/sequence IDs. The implementation supplies
     * crate IDs and absolute run-relative times consistent with its GSROTiming model. Do not retain the
     * hit or emit callback. The shared digitizer must not mutate shared state here; use local or thread-local
     * state. Default: this detector does not contribute to SRO. Frame/overlap policy belongs to crate plugins.
     */
    virtual void stream_hit([[maybe_unused]] GHit* hit, [[maybe_unused]] std::size_t hit_index,
                            [[maybe_unused]] const GSROEventContext& event,
                            [[maybe_unused]] const GSROEmit& emit) const {}

    /**
     * \brief Loads digitization constants (calibration/configuration).
     *
     * Wrapper that logs/checks and delegates to loadConstantsImpl().
     *
     * \param runno Run number.
     * \param variation Variation string.
     * \return true on success.
     */
    [[nodiscard]] bool loadConstants([[maybe_unused]] int runno, [[maybe_unused]] std::string const &variation) {
        check_if_log_defined();
        log->debug(NORMAL, "GDynamicDigitization::load constants");
        return loadConstantsImpl(runno, variation);
    }

    /**
     * \brief Implementation hook for constant loading.
     *
     * Default implementation does nothing and returns true.
     * Replace any previous run's state: startup validation may load other configured runs before transport.
     *
     * \param runno Run number.
     * \param variation Variation string.
     * \return true on success.
     */
    virtual bool loadConstantsImpl([[maybe_unused]] int runno, [[maybe_unused]] std::string const &variation) {
        return true;
    }

    /**
     * \brief Loads the translation table (identity -> electronics address).
     *
     * Wrapper that logs/checks and delegates to loadTTImpl().
     *
     * \param runno Run number.
     * \param variation Variation string.
     * \return true on success.
     */
    [[nodiscard]] bool loadTT([[maybe_unused]] int runno, [[maybe_unused]] std::string const &variation) {
        check_if_log_defined();
        log->debug(
            NORMAL, "GDynamicDigitization::load Translation Table for run %1 with variation %2", runno,
            variation);
        return loadTTImpl(runno, variation);
    }

    /**
     * \brief Implementation hook for translation table loading.
     *
     * Default implementation does nothing and returns true.
     * Replace any previous run's table: startup validation may call this hook before transport starts.
     *
     * \param runno Run number.
     * \param variation Variation string.
     * \return true on success.
     */
    virtual bool loadTTImpl([[maybe_unused]] int runno, [[maybe_unused]] std::string const &variation) { return true; }

    /**
     * \brief Adds hardware-level time/charge and address fields to a digitized record.
     *
     * This routine inserts:
     * - crate/slot/channel from the translation table
     * - TIMEATELECTRONICS and CHARGEATELECTRONICS
     *
     * \param time Time value (time unit follows project conventions; often ns).
     * \param q Charge value (ADC-like integer).
     * \param ghit Input hit providing the translation-table id.
     * \param gdata Digitized record to augment (caller retains ownership).
     */
    void chargeAndTimeAtHardware(int time, int q, const GHit *ghit, GDigitizedData &gdata);

    /**
     * \brief Initializes readout specifications.
     *
     * Wrapper that logs/checks and delegates to defineReadoutSpecsImpl().
     *
     * \return true on success.
     */
    [[nodiscard]] bool defineReadoutSpecs() {
        check_if_log_defined();
        log->debug(NORMAL, "GDynamicDigitization::define readout specs");
        return defineReadoutSpecsImpl();
    };

    /**
     * \brief Implementation hook to define readout specs.
     *
     * Must be implemented by derived classes.
     *
     * \return true on success.
     */
    virtual bool defineReadoutSpecsImpl() = 0;

    /// Readout specs are created during initialization and treated as immutable.
    std::shared_ptr<const GReadoutSpecs> readoutSpecs;

    /// Translation table is typically loaded during initialization and treated as immutable.
    std::shared_ptr<const GTranslationTable> translationTable;

    /**
     * \brief Dynamically instantiates a plugin instance from a dynamic library.
     *
     * This function looks up the \c GDynamicDigitizationFactory symbol and calls it.
     *
     * \param h Dynamic library handle.
     * \param g Options to pass to the plugin instance.
     * \return Newly created plugin instance, or nullptr on failure.
     */
    static GDynamicDigitization *instantiate(const dlhandle h, std::shared_ptr<GOptions> g) {
        if (!h) return nullptr;
        using fptr = GDynamicDigitization* (*)(std::shared_ptr<GOptions>);

        auto sym = dlsym(h, "GDynamicDigitizationFactory");
        if (!sym) return nullptr;

        auto func = reinterpret_cast<fptr>(sym);
        return func(g);
    }

    /**
     * \brief Decides whether a hit should be skipped based on deposited energy.
     *
     * Default behavior skips hits with exactly zero energy if the \c recordZeroEdep option
     * is disabled.
     *
     * \param energy Total deposited energy for the hit.
     * \return true if the hit should be skipped.
     */
    virtual bool decisionToSkipHit(double energy) {
        if (energy == 0 && !recordZeroEdep) {
            return true;
        }
        return false;
    }

    /**
     * \brief Decides whether a step should be skipped before hit creation.
     *
     * This overload gives digitization routines access to the full Geant4 step while
     * preserving the legacy energy-only hook for existing plugins.
     *
     * \param energy Total deposited energy for the step.
     * \param thisStep Geant4 step being processed.
     * \return true if the step should be skipped.
     */
    virtual bool decisionToSkipHit(double energy, [[maybe_unused]] const G4Step* thisStep) {
        return decisionToSkipHit(energy);
    }

    /**
     * \brief Ask whether Geant4 should terminate the track after recording this step's hit.
     *
     * The sensitive detector evaluates this hook only after all processed touchables have created
     * or updated their \c GHit. Returning true therefore preserves the current hit and prevents the
     * track from taking another step.
     *
     * \param thisStep Geant4 step that was recorded.
     * \return true when the framework should apply \c fStopAndKill to the track.
     */
    [[nodiscard]] bool shouldStopTrackAfterHit(const G4Step* thisStep) const {
        check_if_log_defined();
        return shouldStopTrackAfterHitImpl(thisStep);
    }

    /**
     * \brief Plugin hook controlling post-hit track termination.
     *
     * The default keeps the track alive. Detector plugins can override this for terminal sensitive
     * elements such as optical-photon collectors.
     */
    [[nodiscard]] virtual bool shouldStopTrackAfterHitImpl(
        [[maybe_unused]] const G4Step* thisStep) const {
        return false;
    }

    /**
     * \brief Sets the options pointer required by the digitization base.
     *
     * \param g Options object to store for later use.
     *
     * \warning
     * A future refactor may remove this pattern; currently it is required for legacy flows.
     */
    // TODO: REMOVE THIS EVERYWHERE also remove check_if_log_defined
    void set_loggers(const std::shared_ptr<GOptions> &g) { gopts = g; }

    /**
     * \brief Sets the variation used when this routine loads constants / translation tables.
     *
     * Resolved once per geometry load: defaults to the variation of the gsystem the routine
     * belongs to, and is overridden by the \c digitization_variation option when that is set.
     *
     * \param v Variation string to use.
     */
    void setDigitizationVariation(const std::string &v) { digitization_variation = v; }

    /**
     * \brief Returns the variation passed to loadConstants() / loadTT().
     *
     * \return The effective digitization variation for this routine.
     */
    [[nodiscard]] std::string getDigitizationVariation() const { return digitization_variation; }

    /**
     * \brief Resolves this routine's hit-rejection policies from the global options.
     *
     * Reads the \c applyThresholds and \c applyInefficiencies options (each a list of system
     * names, or "all") and records whether \p systemName should apply threshold and/or
     * efficiency rejection during digitization. Called once per geometry load, alongside
     * setDigitizationVariation().
     *
     * \param systemName Name of the gsystem / digitization routine.
     */
    void setHitRejectionPolicies(const std::string &systemName);

    /**
     * \brief Applies this system's ADC-threshold rejection to a digitized hit.
     *
     * Wrapper called automatically by the event action after digitizeHit(). It delegates to the
     * plugin when the system is listed in \c -applyThresholds or the plugin declares its
     * threshold intrinsic. Returning true drops the digitized hit; the true-info row is retained
     * unless \c also_reject_true_info is set, including for intrinsic thresholds.
     *
     * \param ghit The hit being digitized.
     * \param digitizedData The digitized record produced by digitizeHit().
     * \return true if the hit is below threshold and must be dropped.
     */
    [[nodiscard]] bool apply_thresholds(GHit* ghit, GDigitizedData* digitizedData) {
        if (!applyThresholds_ && !thresholds_are_intrinsic_impl()) { return false; }
        return apply_thresholds_impl(ghit, digitizedData);
    }

    /**
     * \brief Plugin hook: is this digitized hit below the per-channel ADC threshold?
     *
     * Implemented by plugins that support threshold rejection. The mutable digitized record may
     * contain transient decision inputs cached by digitizeHitImpl(). Default: keep the hit.
     */
    [[nodiscard]] virtual bool apply_thresholds_impl([[maybe_unused]] GHit* ghit,
                                                     [[maybe_unused]] GDigitizedData* digitizedData) {
        return false;
    }

    /**
     * \brief Declares that this plugin's threshold is intrinsic to its GEMC2 digitization.
     *
     * Intrinsic thresholds run even when the system is absent from \c applyThresholds. The
     * default remains configuration-controlled for backward compatibility.
     */
    [[nodiscard]] virtual bool thresholds_are_intrinsic_impl() const { return false; }

    /**
     * \brief Applies this system's efficiency rejection to a digitized hit.
     *
     * Wrapper called automatically by the event action after digitizeHit(). It delegates to the
     * plugin when the system is listed in \c -applyInefficiencies or the plugin declares its
     * efficiency policy intrinsic. The callback may mutate the digitized record; returning true
     * drops it. The true-info row is retained unless \c also_reject_true_info is set, including
     * for intrinsic efficiency policies.
     *
     * \param ghit The hit being digitized.
     * \param digitizedData The digitized record produced by digitizeHit().
     * \return true if the hit fails the efficiency draw and must be dropped.
     */
    [[nodiscard]] bool apply_efficiency(GHit* ghit, GDigitizedData* digitizedData) {
        if (!applyInefficiencies_ && !efficiencies_are_intrinsic_impl()) { return false; }
        return apply_efficiency_impl(ghit, digitizedData);
    }

    /**
     * \brief Plugin hook: does this digitized hit fail the per-channel efficiency draw?
     *
     * Implemented by plugins that support efficiency policies. The callback can reject the whole
     * hit or mutate part of its output, such as suppressing only a TDC value. Default: keep.
     */
    [[nodiscard]] virtual bool apply_efficiency_impl([[maybe_unused]] GHit* ghit,
                                                     [[maybe_unused]] GDigitizedData* digitizedData) {
        return false;
    }

    /**
     * \brief Declares that this plugin's efficiency policy is intrinsic to GEMC2 digitization.
     *
     * Intrinsic efficiency policies run even when the system is absent from
     * \c applyInefficiencies. The default remains configuration-controlled.
     */
    [[nodiscard]] virtual bool efficiencies_are_intrinsic_impl() const { return false; }

private:
    /// When false, hits with exactly zero deposited energy may be skipped.
    bool recordZeroEdep = false;

    /// Configuration-controlled policies resolved from applyThresholds / applyInefficiencies.
    /// Intrinsic plugin policies are evaluated independently of these flags.
    bool applyThresholds_     = false;
    bool applyInefficiencies_ = false;

    /// Variation used to load constants / translation tables. Defaults to the routine's
    /// gsystem variation; overridden by the digitization_variation option when set.
    std::string digitization_variation = "default";

protected:
    /// Options used by the digitization plugin instance.
    std::shared_ptr<GOptions> gopts;

    /**
     * \brief Ensures options/logging are configured before plugin methods run.
     *
     * If options are not set, prints an error message and exits.
     */
    void check_if_log_defined() const {
        if (gopts == nullptr) {
            std::cerr << guts::KRED
                    << "Fatal Error: GDynamicDigitization: goption is not set for this plugin or one of the loggers is null."
                    << std::endl;
            std::cerr << "The set_loggers function needs to be called." << std::endl;
            std::cerr << "For example: dynamicRoutines[\"ctof\"]->set_loggers(gopts);" << std::endl;
            std::cerr << guts::RST << std::endl;
            exit(1);
        }
    }
};

namespace gdynamicdigitization {
    using dRoutinesMap = std::unordered_map<std::string, std::shared_ptr<GDynamicDigitization> >;

    /**
     * \brief Loads a single dynamic routine and returns it.
     *
     * \param plugin_name Name of the plugin library/object.
     * \param gopts Shared options.
     * \return Loaded plugin instance.
     */
    inline std::shared_ptr<GDynamicDigitization> load_dynamicRoutine(const std::string &plugin_name,
                                                                     const std::shared_ptr<GOptions> &gopts) {
        GManager manager(gopts);
        return manager.LoadAndRegisterObjectFromLibrary<GDynamicDigitization>(plugin_name, gopts);
    }

    /**
     * \brief Loads multiple dynamic routines and returns an immutable shared map.
     *
     * The returned map is shared and treated as immutable to prevent accidental mutation
     * across threads.
     *
     * \param plugin_names Names of plugins to load.
     * \param gopts Shared options.
     * \return Shared pointer to an immutable map of plugin name -> routine instance.
     */
    inline std::shared_ptr<const dRoutinesMap> dynamicRoutinesMap(const std::vector<std::string> &plugin_names,
                                                                  const std::shared_ptr<GOptions> &gopts) {
        auto log = std::make_shared<GLogger>(gopts, SFUNCTION_NAME, GDIGITIZATION_LOGGER);
        GManager manager(gopts);

        auto routines = std::make_shared<dRoutinesMap>();

        for (const auto &plugin: plugin_names) {
            routines->emplace(plugin, manager.LoadAndRegisterObjectFromLibrary<GDynamicDigitization>(plugin, gopts));
            log->info(0, "dynamicRoutinesMap[%1]: %2", plugin, (*routines)[plugin]);
        }

        return routines;
    }
} // namespace gdynamicdigitization
