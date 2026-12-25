/* cf-test
purpose = "Mutable and const iterators interoperate in both orders for comparison and distance."
clauses = ["string.iterators", "iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto i = s.begin();
  auto j = s.cbegin();
  return i == j && j == i && i - j == 0 && j - i == 0 &&
         s.cend() - i == 3 && i < j + 1 && i + 1 > j ? 42 : 1;
}
