#include "tools/arguments.hpp"

namespace cf {
namespace {
bool blank(char c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' ||
         c == '\v';
}

// GNU response files use shell-like quoting (without expansion). In CL
// mode only double quotes have special meaning, and a Windows directory
// separator is literal unless a run of them precedes a quote.
struct Response {
  Options &opt;
  bool cl;
  vector<string> words;
  bool literal = false;
  uint64_t remaining = 16 * 1024 * 1024;

  Result<void> expand(const string &word, unsigned depth) {
    if (literal || word.size() < 2 || word[0] != '@') {
      literal |= word == "--";
      if (words.size() >= 131072)
        return failure("too many driver arguments", "E.driver.response");
      words.push_back(word);
      return {};
    }
    if (cl && depth)
      return failure("CL response files cannot be nested", "E.driver.response");
    if (depth >= 32)
      return failure("response file nesting limit exceeded",
                     "E.driver.response");
    if (opt.response_files.size() >= 4096)
      return failure("too many response files", "E.driver.response");
    auto &project = opt.project;
    auto path = word.substr(1);
    if (path == "-" || !project.contains(path))
      return failure("cannot open response file '" + path + "'",
                     "E.driver.response");
    auto size = project.size(path);
    if (!size)
      return std::unexpected(std::move(size).error());
    // Count even empty files so repeated nesting cannot expand unboundedly.
    if (*size >= remaining)
      return failure("response files exceed the driver limit",
                     "E.driver.response");
    remaining -= *size + 1;
    opt.response_files.push_back(path);
    auto input = project.read(path);
    if (!input)
      return std::unexpected(std::move(input).error());
    string_view s = *input;
    if (s.starts_with("\xef\xbb\xbf"))
      s.remove_prefix(3);
    if (s.find('\0') != string_view::npos)
      return failure("expected a text response file without NUL bytes: " + path,
                     "E.driver.response");
    size_t i = 0;
    while (i < s.size()) {
      while (i < s.size() && blank(s[i]))
        ++i;
      if (i == s.size())
        break;
      string token;
      char quote = 0;
      while (i < s.size() && (quote || !blank(s[i]))) {
        char c = s[i++];
        if (c == '\\' && cl) {
          auto start = i - 1;
          while (i < s.size() && s[i] == '\\')
            ++i;
          size_t n = i - start;
          if (i == s.size() || s[i] != '"') {
            token.append(n, '\\');
            continue;
          }
          token.append(n / 2, '\\');
          if (n % 2) {
            token += '"';
            ++i;
          }
        } else if (c == '\\' && !cl && quote != '\'') {
          if (i == s.size())
            return failure("incomplete escape in " + path, "E.driver.response");
          token += s[i++];
        } else if (quote && c == quote) {
          if (cl && i < s.size() && s[i] == '"') {
            token += '"';
            ++i;
          } else
            quote = 0;
        } else if (!quote && (c == '"' || (!cl && c == '\'')))
          quote = c;
        else
          token += c;
      }
      if (quote)
        return failure("unterminated quote in " + path, "E.driver.response");
      if (auto result = expand(token, depth + 1); !result)
        return result;
    }
    return {};
  }
};
} // namespace

Result<vector<string>> expand_arguments(Options &opt, int argc, char **argv,
                                        int first) {
  Response r{opt, opt.cl_mode, {argv[0]}};
  for (int i = first; i < argc; ++i)
    if (auto result = r.expand(argv[i], 0); !result)
      return std::unexpected(std::move(result).error());
  return std::move(r.words);
}
} // namespace cf
