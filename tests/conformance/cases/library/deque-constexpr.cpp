/* cf-test
purpose = "Allow dynamic deque storage in constant evaluation starting in C++26."
clauses = ["deque.overview","deque.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_constexpr_deque = 202502}
*/
#include <deque>
constexpr int f() {
  std::deque<int> d;
  d.emplace_back(40);
  d.emplace_front(2);
  return d.front() + d.back();
}
static_assert(f() == 42);
int main() { return f(); }
