/* cf-test
purpose = "A zero position and count denote an empty replacement range."
clauses = ["string.iterators", "string.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto &same = s.replace(0, 0, 2, 'x');
  return &same == &s && s == "xxabc" ? 42 : 1;
}
