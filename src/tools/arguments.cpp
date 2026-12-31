#include "tools/arguments.hpp"
#include <cstdlib>

namespace cf {
namespace {
bool directory_name(const string &path) {
  return path.ends_with('/') || path.ends_with('\\');
}

string cl_output(const string &name, const string &input, const char *suffix) {
  fs::path result(name);
  if (name.empty() || directory_name(name))
    result /= fs::path(input).stem();
  if (name.empty() || directory_name(name) || !result.has_extension())
    result += suffix;
  return result.string();
}

// Translate CL spellings once, before the ordinary driver parses options.
// Do not feed unknown slash switches to the filesystem or pass arbitrary
// linker switches through. In particular /MT and /MDd are different CRTs.
Result<vector<string>> translate_cl(Options &opt, const vector<string> &in) {
  vector<string> out{in.front(), "--target=x86_64-windows-msvc",
                     "-fms-extensions", "-D_MT=1", "-D_DLL=1"};
  bool linking = false;
  for (size_t i = 1; i < in.size(); ++i) {
    auto &arg = in[i];
    if (arg == "--") {
      out.insert(out.end(), in.begin() + i, in.end());
      break;
    }
    if (arg.size() < 2 || (arg[0] != '/' && arg[0] != '-') ||
        arg.starts_with("--")) {
      out.push_back(arg);
      continue;
    }
    string name = arg.substr(1);
    if (linking) {
      string key = name.substr(0, name.find(':'));
      for (auto &c : key)
        if (c >= 'a' && c <= 'z')
          c += 'A' - 'a';
      auto value = name.substr(key.size());
      if (key == "NOLOGO" && value.empty())
        continue;
      if (key == "DLL" && value.empty()) {
        out.push_back("-shared");
        continue;
      }
      if (!value.starts_with(':') || value.size() == 1)
        return failure("unsupported linker option '" + arg + "'",
                       "E.driver.cl");
      value.erase(0, 1);
      if (key == "LIBPATH")
        out.push_back("-L" + value);
      else if (key == "OUT")
        opt.cl_image = value;
      else if (key == "IMPLIB")
        out.push_back("--implib=" + value);
      else if (key == "STACK")
        out.push_back("--stack-reserve=" + value);
      else if (key == "INCREMENTAL")
        out.push_back("/incremental:" + value);
      else if (key == "OPT") {
        for (auto &c : value)
          if (c >= 'a' && c <= 'z')
            c += 'A' - 'a';
        if (value != "REF" && value != "NOREF")
          return failure("unsupported linker option '" + arg + "'",
                         "E.driver.cl");
        out.push_back(value == "REF" ? "-Wl,--gc-sections"
                                     : "-Wl,--no-gc-sections");
      } else if (key != "MACHINE" || (value != "x64" && value != "X64"))
        return failure("unsupported linker option '" + arg + "'",
                       "E.driver.cl");
      continue;
    }
    if (name == "link") {
      linking = true;
      continue;
    }
    if (name == "nologo" || name == "utf-8" || name == "EHsc" ||
        name == "permissive-" || name == "Zc:__cplusplus" ||
        name == "Zc:wchar_t" || name == "Zc:preprocessor" || name == "MD" ||
        name == "GR")
      continue; // Already the behavior of this driver and runtime.
    if (name == "w" || name == "W0") {
      out.push_back("-w");
      continue;
    }
    if (name == "Gy" || name == "Gy-" || name == "Gw" || name == "Gw-") {
      string prefix = name.ends_with('-') ? "-fno-" : "-f";
      out.push_back(prefix +
                    (name[1] == 'y' ? "function-sections" : "data-sections"));
      continue;
    }
    if (name == "Zl") {
      opt.omit_default_libraries = true;
      out.push_back("-D_VC_NODEFAULTLIB=1");
      continue;
    }
    if (name == "TP") {
      opt.force_cpp = true;
      continue;
    }
    if (name == "showIncludes") {
      opt.show_includes = true;
      continue;
    }
    if (name == "X") {
      opt.ignore_env = true;
      continue;
    }
    if (name.starts_with("std:")) {
      auto version = name.substr(4);
      if (version == "c++latest")
        version = "c++26";
      else if (version == "c++23preview")
        version = "c++23";
      if (version != "c++20" && version != "c++23" && version != "c++26")
        return failure("unsupported CL language option '" + arg + "'",
                       "E.driver.cl");
      out.push_back("-std=" + version);
    } else if (name == "?")
      out.push_back("--help");
    else if (name == "Zs")
      out.push_back("-fsyntax-only");
    else if (name == "c")
      out.push_back("-c");
    else if (name == "EP" || name == "E")
      out.push_back("-E");
    else if (name == "LD")
      out.push_back("-shared");
    else if (name == "Od")
      out.push_back("-O0");
    else if (name == "O1" || name == "O2")
      out.push_back("-" + name);
    else if (name.starts_with("Fo") || name.starts_with("Fe") ||
             name.starts_with("FI") || name.starts_with("external:I") ||
             name[0] == 'D' || name[0] == 'U' || name[0] == 'I') {
      bool file = name[0] == 'F';
      auto value = name.substr(file ? 2 : name[0] == 'e' ? 10 : 1);
      if (file && value.starts_with(':'))
        value.erase(0, 1);
      if (value.empty() && i + 1 < in.size()) {
        auto &next = in[i + 1];
        if (!next.starts_with('-') &&
            (!next.starts_with('/') || next.find('/', 1) != string::npos))
          value = in[++i];
      }
      if (value.empty())
        return failure("missing argument to '" + arg + "'", "E.driver.cl");
      if (name.starts_with("FI"))
        out.push_back("-FI" + value);
      else if (file)
        (name[1] == 'o' ? opt.cl_object : opt.cl_image) = std::move(value);
      else if (name[0] == 'e')
        out.push_back("-isystem" + value);
      else
        out.push_back("-" + name.substr(0, 1) + value);
    } else if ((arg[0] == '-' && (!arg.starts_with("-o") || arg == "-o")) ||
               (arg[0] == '/' && (arg.find('/', 1) != string::npos ||
                                  arg.find('\\', 1) != string::npos)))
      out.push_back(arg);
    else
      return failure("unsupported CL option '" + arg + "'", "E.driver.cl");
  }
  return out;
}
} // namespace

Result<vector<string>> driver_arguments(Options &opt, int argc, char **argv) {
  int first = 1;
  opt.cl_mode = opt.tool == "cfcpp-cl";
  if (opt.cl_mode)
    opt.tool = "cfcpp";
  if (opt.tool == "cfcpp" && argc > 1 &&
      string_view(argv[1]).starts_with("--driver-mode=")) {
    auto mode = string_view(argv[1]).substr(14);
    if (mode != "cl" && mode != "g++")
      return failure("unsupported driver mode '" + string(mode) + "'");
    opt.cl_mode = mode == "cl";
    ++first;
  }
  auto args = expand_arguments(opt, argc, argv, first);
  if (args && opt.cl_mode)
    return translate_cl(opt, *args);
  return args;
}

Result<void> finish_arguments(Options &opt) {
  if (!opt.cl_mode)
    return {};
  if (opt.target.abi != Target::MSVC || !opt.target.windows_x64())
    return failure("CL mode requires the Windows x64 MSVC target",
                   "E.driver.cl");
  if (opt.freestanding || opt.nostdlib)
    return failure("CL mode uses the shared Microsoft CRT", "E.driver.cl");
  if (!opt.force_cpp)
    for (auto &path : opt.inputs)
      if (path.ends_with(".c"))
        return failure("C input is unsupported; use /TP to select C++",
                       "E.driver.cl");
  if (!opt.cl_object.empty() || !opt.cl_image.empty()) {
    if (!opt.output.empty())
      return failure("cannot combine -o with /Fo or /Fe", "E.driver.cl");
    if (!opt.cl_object.empty() && opt.action != Action::Object)
      return failure("use /Fo with /c for a separate object", "E.driver.cl");
    if (!opt.cl_image.empty() && opt.action != Action::Link)
      return failure("use /Fe when linking", "E.driver.cl");
  }
  if (!opt.inputs.empty() && opt.output.empty()) {
    if (opt.action == Action::Link)
      opt.output = cl_output(opt.cl_image, opt.inputs.front(),
                             opt.shared ? ".dll" : ".exe");
    else if (opt.action == Action::Object && !opt.cl_object.empty()) {
      if (opt.inputs.size() > 1 && !directory_name(opt.cl_object))
        return failure("a single /Fo file requires one source", "E.driver.cl");
      if (opt.inputs.size() == 1)
        opt.output = cl_output(opt.cl_object, opt.inputs.front(), ".obj");
    }
  }
#ifdef _WIN32
  // Let -I and the compiler's own hosted library win over SDK headers.
  if (!opt.ignore_env && !opt.nostdinc && opt.sysroot.empty())
    if (auto env = std::getenv("INCLUDE")) {
      string_view dirs = env;
      while (!dirs.empty()) {
        auto end = dirs.find(';');
        if (end)
          opt.after_include.emplace_back(string(dirs.substr(0, end)));
        if (end == string_view::npos)
          break;
        dirs.remove_prefix(end + 1);
      }
    }
#endif
  return {};
}
} // namespace cf
