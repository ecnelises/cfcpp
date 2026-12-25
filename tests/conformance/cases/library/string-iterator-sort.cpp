/* cf-test
purpose = "A ranges algorithm writes through the mutable string iterator."
clauses = ["string.iterators", "iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <algorithm>
int main() {
  std::string s = "zab";
  std::ranges::sort(s);
  return s == "abz" ? 42 : 1;
}
