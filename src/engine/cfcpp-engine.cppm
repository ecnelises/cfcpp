module;
#include "engine/engine.hpp"
#include "engine/options.hpp"

export module cfcpp:engine;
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
