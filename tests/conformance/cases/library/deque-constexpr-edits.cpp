/* cf-test
purpose = "Mix insertion, erasure, resizing and copying during constant evaluation."
clauses = ["deque.cons","deque.capacity","deque.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_constexpr_deque = 202502}
*/
#include <deque>
constexpr int f() {
  std::deque<int> d{1, 2, 3};
  d.insert(d.begin() + 1, 40);
  d.pop_front();
  d.pop_back();
  d.resize(3);
  std::erase(d, 0);
  std::deque<int> e(d);
  d.clear();
  e.shrink_to_fit();
  return e[0] + e[1];
}
static_assert(f() == 42);
int main() { return f(); }
