/* cf-test
purpose = "Preserve the exception thrown by a failing output buffer."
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
struct B : std::streambuf {
  int_type overflow(int_type) override { throw 42; }
};
int main() {
  B b;
  std::ostream s(&b);
  s.exceptions(s.badbit);
  try {
    std::print(s, "a");
  } catch (int n) {
    return s.bad() ? n : 1;
  }
  return 2;
}
