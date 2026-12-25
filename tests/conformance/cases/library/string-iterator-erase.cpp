/* cf-test
purpose = "A mutable first iterator and const last iterator can specify a string erasure."
clauses = ["string.iterators", "string.erase"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto i = s.erase(s.begin() + 1, s.cend());
  return i == s.end() && s == "a" ? 42 : 1;
}
