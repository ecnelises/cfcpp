module;
#include "ir/choices.hpp"
#include "ir/ir.hpp"
#include "ir/race.hpp"
#include "ir/vm.hpp"

export module cfcpp.ir;
export import cfcpp.base;

export namespace cf {
using ::cf::AnalysisOptions;
using ::cf::CreationSet;
using ::cf::Decision;
using ::cf::source_order;
} // namespace cf

export namespace cf::ir {
using ::cf::ir::ArgumentOrder;
using ::cf::ir::ArgumentRegion;
using ::cf::ir::ArgumentSite;
using ::cf::ir::ChoicePlan;
using ::cf::ir::ChoiceTrace;
using ::cf::ir::ConflictRule;
using ::cf::ir::CreationReport;
using ::cf::ir::DataRace;
using ::cf::ir::ExcludedCall;
using ::cf::ir::Function;
using ::cf::ir::LifetimeEffect;
using ::cf::ir::MemoryAccess;
using ::cf::ir::Module;
using ::cf::ir::optimize;
using ::cf::ir::RaceDetector;
using ::cf::ir::RaceReport;
using ::cf::ir::Type;
using ::cf::ir::VM;
} // namespace cf::ir
