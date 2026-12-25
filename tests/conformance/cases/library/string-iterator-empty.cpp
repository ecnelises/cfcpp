/* cf-test
purpose = "The empty string's begin and end denote the same contiguous position."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <memory>
int main() {
  std::string s;
  auto b = s.cbegin();
  auto e = s.end();
  return e - b == 0 && b == e && (b <=> e) == 0 &&
         std::to_address(s.begin()) == s.data() ? 42 : 1;
}
