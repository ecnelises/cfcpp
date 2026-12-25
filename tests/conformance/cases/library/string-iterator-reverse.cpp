/* cf-test
purpose = "Mutable and const reverse iterators retain distance and indexing."
clauses = ["string.iterators", "iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto a = s.rbegin();
  auto b = s.crend();
  return b - a == 3 && *a == 'c' && a[1] == 'b' ? 42 : 1;
}
