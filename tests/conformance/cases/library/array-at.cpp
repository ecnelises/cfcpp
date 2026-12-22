/* cf-test
purpose = "The checked accessor throws out_of_range at the end of both empty and nonempty arrays."
clauses = ["array.members","sequence.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <array>
#include <stdexcept>
int main() {
  const std::array<int,1> a{42};
  std::array<int,0> b{};
  try { a.at(1); return 1; }
  catch(const std::out_of_range&) {}
  try { b.at(0); return 2; }
  catch(const std::out_of_range&) { return a.at(0); }
}
