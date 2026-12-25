/* cf-test
purpose = "Form a mutable span over a string without losing contiguity."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <span>
int main() {
  std::string s = "abc";
  static_assert(std::ranges::contiguous_range<std::string>);
  std::span<char> v(s);
  v[1] = 'x';
  return s == "axc" ? 42 : 1;
}
