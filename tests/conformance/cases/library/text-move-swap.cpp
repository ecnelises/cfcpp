/* cf-test
purpose = "Swap strings of different sizes while keeping a reassigned move source usable."
clauses = ["string.cons","string.swap","string.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s(100, 'a');
  auto m = std::move(s);
  m.resize(2);
  s = "cd";
  m.swap(s);
  return s == "aa" && m == "cd" ? 42 : 1;
}
