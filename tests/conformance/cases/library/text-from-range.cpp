/* cf-test
purpose = "Construct a string from a non-terminated character range."
clauses = ["string.cons"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_containers_ranges = 202202 }
years = [23,26]
*/
#include <string>
int main() {
  char c[3] = {'x', 'y', 'z'};
  std::string s(std::from_range, c);
  return s == "xyz" ? 42 : 1;
}
