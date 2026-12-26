#include "front/diagnostic.hpp"
#include "front/reflection.hpp"
#include "front/union.hpp"
#include "ir/vm.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Report a public query at the caller of the outermost std::meta wrapper.
// Looking up a site for tracing must not itself create reflection handles.
struct QueryOrigin {
  const Loc *site;
  Function *from = nullptr;
  Function *caller = nullptr;

  QueryOrigin(Context &ctx, ir::VM &vm, const Loc &loc) : site(&loc) {
    auto &functions = ctx.functions;
    auto &trace = vm.call_trace();
    for (size_t i = trace.size(); i--;) {
      auto &[where, symbol] = trace[i];
      auto f = std::ranges::find(functions, symbol, &Function::symbol);
      if (f == functions.end())
        break;
      if (!f->name.starts_with("std::meta::")) {
        caller = &*f;
        break;
      }
      site = &where;
      from = &*f;
    }
  }
};

// Only a library-specified exception is catchable by the evaluated program.
// Invalid evaluations, resource limits and errors in a nested instantiation
// remain compiler diagnostics.
struct QueryFailure {
  string message;
  Loc where;
  uint64_t from = 0;
  string caller;

  void capture(ReflectionStore &store, ir::VM &vm, const Error &e) {
    message = e.what();
    QueryOrigin origin(store.ctx, vm, e.loc);
    where = *origin.site;
    from = origin.from ? store.function(origin.from) : 0;
    caller = origin.caller ? unqualified(origin.caller->name) : "";
    if (from)
      if (auto end = message.find(": "); end != string::npos)
        message.replace(0, end, unqualified(store.get(from, where).name));
  }
};
} // namespace

const Loc &ReflectionStore::query_site(ir::VM &vm, const Loc &loc) const {
  // This is also the point of instantiation in a substitution diagnostic.
  // The trace budget must never change it.
  return *QueryOrigin(ctx, vm, loc).site;
}

void EvaluationContext::install_reflection(Context &ctx, ir::VM &vm) {
  auto &store = *ctx.reflections;
  if (ctx.modules)
    module = ctx.modules->current;
  vm.constant_call = [this, &store, &vm, failure = QueryFailure{}](
                         string_view name, Operands args, const Loc &loc,
                         string &erased_type) mutable -> uint64_t {
    name.remove_prefix(string_view("__cf_meta_").size());
    auto text = [&](string value) {
      value.push_back(0);
      auto &types = store.ctx.types;
      auto elem = types.qualify(types[K::Char], true);
      auto t = types.array(elem, int(value.size()), loc);
      return store.promote(vm, ir::Data{"", std::move(value), 1, true, true},
                           t);
    };
    if (name == "ptr_failure")
      return failure.message.empty() ? 0
                                     : text(std::exchange(failure.message, {}));
    if (name == "failure_from")
      return failure.from;
    if (name == "failure_line")
      return failure.where.line;
    if (name == "failure_column")
      return failure.where.column;
    if (name == "ptr_failure_file")
      return text(failure.where.file);
    if (name == "ptr_failure_function")
      return text(failure.caller);
    try {
      auto result = store.query(*this, vm, name, args, loc);
      // extract<T> returns the address of a checked object through the
      // void* service boundary. Preserve the designated type just as for
      // a conversion performed by the guest.
      if (result && name == "ptr_extract" && args.size() == 2) {
        auto type = store.get(args[1], loc).type;
        erased_type = similar_type_id(type->ref() ? type->elem : type);
      }
      return result;
    } catch (const Error &e) {
      if (e.code != "E.reflect.exception" &&
          !(name.contains("trait_") && invalid_signature(e)))
        throw;
      failure.capture(store, vm, e);
      return 0;
    }
  };
}
} // namespace cf::front
