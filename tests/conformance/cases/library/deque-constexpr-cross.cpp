/* cf-test
purpose = "Traverse blocks in a constant expression and preserve the iterator before a suffix erasure."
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
  for (int i = 0; i < 68; ++i)
    d.push_front(i);
  auto it = d.begin() + 25;
  d.erase(d.end() - 1);
  return it - d.cbegin() == 25 ? *it : 1;
}
static_assert(f() == 42);
int main() { return f(); }
