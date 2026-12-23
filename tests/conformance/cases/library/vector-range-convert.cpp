/* cf-test
purpose = "Construct strings from range references convertible to the value type."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
#include <string>
int main() {
  const char *a[] = {"hello", "world"};
  std::vector<std::string> words(std::from_range, a);
  return words.size() == 2 && words[0] == "hello" && words[1] == "world" ? 42
                                                                         : 1;
}
