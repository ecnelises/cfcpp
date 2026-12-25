module;
#include "engine/engine.hpp"
#include "engine/options.hpp"
#include "engine/protocol.hpp"

export module cfcpp;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf {
using ::cf::AnalysisPath;
using ::cf::AnalysisReport;
using ::cf::Compilation;
using ::cf::CompileRequest;
using ::cf::ContractMode;
using ::cf::Engine;
using ::cf::Execution;
using ::cf::ModuleOutput;
using ::cf::Product;
using ::cf::RunOptions;
using ::cf::RunReport;
} // namespace cf

export namespace cf::wire {
using ::cf::wire::capabilities;
using ::cf::wire::replay;
using ::cf::wire::request_bytes;
using ::cf::wire::result_bytes;
using ::cf::wire::submit;
} // namespace cf::wire
