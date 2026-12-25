/* cf-test
purpose = "The addresses of begin and end track the contiguous payload and terminator."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <memory>
int main() {
  std::string s = "abc";
  return std::to_address(s.begin()) == s.data() &&
         std::to_address(s.cend()) == s.data() + 3 ? 42 : 1;
}
