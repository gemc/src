#include <gemc/gdynamicDigitization/gFluxDigitization.h>

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
bool mode(const char* expected) {
	const auto* value = std::getenv("GEMC_TEST_FAILURE");
	return value && std::string(value) == expected;
}
}

class RunPreparationProbe : public GFluxDigitization {
public:
	using GFluxDigitization::GFluxDigitization;

	bool loadConstantsImpl(int run, const std::string&) override {
		std::cout << "PREPARE constants " << run << std::endl;
		run_ = run;
		if (badRun(run)) {
			if (mode("constants_throw")) { throw std::runtime_error("synthetic constants failure"); }
			if (mode("constants")) { return false; }
		}
		return true;
	}

	bool loadTTImpl(int run, const std::string&) override {
		std::cout << "PREPARE translation " << run << std::endl;
		if (badRun(run)) {
			if (mode("translation_throw")) { throw std::runtime_error("synthetic translation failure"); }
			if (mode("translation")) { return false; }
		}
		return true;
	}

	std::unique_ptr<GDigitizedData> digitizeHitImpl(GHit* hit, size_t index) override {
		G4cout << "TRANSPORT conditions " << run_ << G4endl;
		auto data = GFluxDigitization::digitizeHitImpl(hit, index);
		data->includeVariable("conditions_run", run_);
		data->includeTransientVariable("probe_index", static_cast<double>(index));
		return data;
	}

	bool apply_thresholds_impl(GHit*, GDigitizedData* data) override { return reject(data); }
	bool apply_efficiency_impl(GHit*, GDigitizedData* data) override { return reject(data); }
	bool thresholds_are_intrinsic_impl() const override { return intrinsic("threshold"); }
	bool efficiencies_are_intrinsic_impl() const override { return intrinsic("efficiency"); }

private:
	int run_ = -1;

	static bool badRun(int run) {
		const auto* value = std::getenv("GEMC_TEST_BAD_RUN");
		return value && run == std::stoi(value);
	}

	static bool intrinsic(const char* policy) {
		const auto* value = std::getenv("GEMC_TEST_INTRINSIC");
		return value && std::string(value) == policy;
	}

	static bool reject(GDigitizedData* data) {
		return static_cast<int>(data->getTransientVariable("probe_index")) % 2 == 0;
	}
};

extern "C" GDynamicDigitization* GDynamicDigitizationFactory(const std::shared_ptr<GOptions>& options) {
	return new RunPreparationProbe(options);
}
