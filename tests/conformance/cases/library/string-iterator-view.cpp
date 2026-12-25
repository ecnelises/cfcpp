/* cf-test
purpose = "Build a string view with a mutable iterator and a const sentinel."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <string_view>
int main() {
  std::string s = "abc";
  std::string_view v(s.begin(), s.cend());
  return v.data() == s.data() && v.size() == 3 && v[0] == 'a' ? 42 : 1;
}
