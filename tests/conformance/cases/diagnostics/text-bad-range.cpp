/* cf-test
purpose = "Require the range element to be convertible to a character."
clauses = ["string.cons"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
reference_requires = { __cpp_lib_containers_ranges = 202202 }
*/
#include <string>
int main() {
  struct Element {};
  Element ar[2]{};
  std::string x(std::from_range, ar); // cf-fail
}
