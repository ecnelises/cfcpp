/* cf-test
purpose = "Respect a failed sentry before printing."
clauses = ["ostream.formatted.print"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_print = 202207}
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
#include <ostream>
#include <sstream>
#include <print>
int main() {
  std::ostringstream s;
  s.setstate(s.failbit);
  std::print(s, "{}", 42);
  return s.view().empty() && !s.bad() ? 42 : 1;
}
