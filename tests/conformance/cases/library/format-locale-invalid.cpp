/* cf-test
purpose = "Reject locale-specific presentation for a runtime string argument."
clauses = ["format.functions","format.string.std"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
#include <locale>
#include <string>
struct Punct : std::numpunct<char> {
  char do_thousands_sep() const override { return '.'; }
  char do_decimal_point() const override { return ','; }
  std::string do_grouping() const override { return "\3\2"; }
  std::string do_truename() const override { return "yes"; }
  std::string do_falsename() const override { return "no"; }
};
std::locale local() { return std::locale(std::locale::classic(), new Punct); }
int main() {
  const char *t = "a";
  try {
    std::vformat(local(), "{:L}", std::make_format_args(t));
  } catch (const std::format_error &) {
    return 42;
  }
  return 1;
}
