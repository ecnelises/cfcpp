/* cf-test
purpose = "Changing the end of a C string and a stored bit proxy affects later formatting."
clauses = ["format.arg", "format.arg.store", "vector.bool.fmt"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <vector>
int main() {
  char text[8] = "abc";
  std::vector<bool> flags(2, false);
  auto proxy = flags[0];
  auto store = std::make_format_args(text, proxy);
  text[1] = 0;
  flags[0] = true;
  return std::vformat("{} {}", store) == "a true" ? 42 : 1;
}
