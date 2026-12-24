#include "ir/vm.hpp"
#include "base/utf8.hpp"
#include "tools/link.hpp"
#include <algorithm>
#include <iostream>
#include <limits>

namespace cf {
namespace {
struct Invocation {
  string entry;
  vector<uint64_t> args;
  vector<string> argv;
  string input;
};

Result<uint64_t> run_guest(const Options &opt, ir::VM &vm, Invocation request) {
  vm.limit = opt.vm_steps;
  vm.depth_limit = opt.vm_depth;
  if (request.input.size() > vm.memory_limit)
    return failure("VM input exceeds memory limit", "E.vm.limit");
  vm.input = std::move(request.input);
  if (request.entry.empty())
    request.entry = "main";
  if (!request.argv.empty() &&
      (!request.args.empty() || request.entry != "main"))
    return failure("main arguments cannot be combined with raw --arg or "
                   "alternate entry points");
  vm.program_arguments.push_back(opt.program_name.value_or(
      opt.inputs.empty() ? "cfcpp-vm" : opt.inputs.front()));
  for (auto &arg : request.argv)
    vm.program_arguments.push_back(std::move(arg));
  return vm.run(request.entry, request.args);
}

Json result_json(const ir::Module &m, ir::VM &vm, uint64_t result) {
  auto report = m.dialect.describe(
      {{"result", int64_t(result)}, {"steps", int64_t(vm.steps)}});
  // Guest streams are byte strings. Keep even non-UTF-8 output lossless
  // without placing an invalid string in the JSON response.
  auto stream = [&](string key, string &data) {
    if (valid_utf8(data))
      report[key] = std::move(data);
    else
      report[key + "_hex"] = hex_bytes(data);
  };
  stream("stdout", vm.output);
  stream("stderr", vm.errors);
  return report;
}

Invocation parse_request(const Json &row, const string &entry) {
  Invocation request{entry};
  for (auto &[key, value] : row.object()) {
    if (key == "entry") {
      request.entry = value.str();
      if (request.entry.empty())
        throw std::runtime_error("empty entry name");
    } else if (key == "args") {
      for (auto &n : value.array())
        request.args.push_back(n.number());
    } else if (key == "argv") {
      for (auto &arg : value.array()) {
        if (arg.str().contains('\0'))
          throw std::runtime_error("embedded null in argv");
        request.argv.push_back(arg.str());
      }
    } else if (key == "input") {
      request.input = value.str();
    } else if (key == "input_hex") {
      if (row.object().contains("input"))
        throw std::runtime_error("choose input or input_hex");
      try {
        request.input = unhex(value.str());
      } catch (const Error &e) {
        throw std::runtime_error(e.what());
      }
    } else if (key != "id") {
      throw std::runtime_error("unknown request field '" + key + "'");
    }
  }
  return request;
}

Json respond(const Options &opt, const ir::Module &m, const string &entry,
             string_view line, bool overflow, int64_t index) {
  Json report, id;
  try {
    if (overflow)
      throw std::runtime_error("request exceeds 1 MiB");
    auto row = Json::parse(line);
    if (auto &key = row.get("id"); !key.null()) {
      if (!std::holds_alternative<string>(key.data))
        key.number();
      id = key;
    }
    auto request = parse_request(row, entry);
    auto symbol = request.entry.empty() ? "main" : string_view(request.entry);
    if (std::ranges::none_of(m.functions, [&](const ir::Function &fn) {
          return fn.name == symbol && !fn.code.empty();
        }))
      throw Error({}, "no entry function '" + string(symbol) + "'",
                  "E.vm.unresolved");
    // Only the verified module is shared. A failed run can leave arbitrary
    // guest state including suspended threads and incomplete initializers.
    ir::VM vm(m, false, opt.vm_memory);
    auto result = run_guest(opt, vm, std::move(request));
    if (!result)
      throw std::move(result).error();
    report = result_json(m, vm, *result);
    report["status"] = "ok";
  } catch (const Error &e) {
    report["error"] = e.json();
  } catch (const std::runtime_error &e) {
    report["error"] = Error({}, e.what(), "E.input").json();
  }
  if (!report.get("error").null())
    report["status"] = "error";
  report["format"] = "cfcpp.vm.result/1";
  report["line"] = index;
  if (!id.null())
    report["id"] = std::move(id);
  return report;
}

Result<int> batch(const Options &opt, const ir::Module &m,
                  const string &entry) {
  vector<char> buffer((1 << 20) + 1);
  int64_t index = 0;
  for (;;) {
    std::cin.getline(buffer.data(), buffer.size());
    auto n = std::cin.gcount();
    if (std::cin.bad())
      return failure("cannot read VM requests");
    if (std::cin.eof() && !n)
      break;
    bool overflow = std::cin.fail() && !std::cin.eof();
    if (overflow) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      if (std::cin.bad())
        return failure("cannot read VM requests");
    } else if (!std::cin.eof())
      --n; // getline includes the delimiter in gcount.
    auto row = respond(opt, m, entry, string_view(buffer.data(), n), overflow,
                       ++index);
    if (auto out = opt.send_json(row); !out)
      return out;
  }
  return 0;
}
} // namespace

Result<int> execute_vm(const Options &opt, const ir::Module &m, string entry,
                       bool json) {
  if (opt.vm_batch)
    return batch(opt, m, entry);
  ir::VM vm(m, false, opt.vm_memory);
  Invocation request{std::move(entry), opt.arguments, opt.program_arguments};
  if (opt.vm_input)
    request.input = *opt.vm_input;
  if (opt.vm_input_file) {
    auto input = read_file(*opt.vm_input_file);
    if (!input)
      return std::unexpected(std::move(input).error());
    request.input = std::move(*input);
  }
  auto result = run_guest(opt, vm, std::move(request));
  if (!result)
    return std::unexpected(std::move(result).error());
  if (json)
    return opt.send_json(result_json(m, vm, *result));
  std::cout << vm.output;
  std::cerr << vm.errors;
  return *result & 255;
}
} // namespace cf
