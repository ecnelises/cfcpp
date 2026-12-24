/* cf-test
purpose = "Keep the non-null pointer and ownership postconditions for zero-length shared arrays."
clauses = ["expr.const", "util.smartptr.shared.create"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
struct Entry {
  Entry() = delete;
  constexpr Entry(int) {}
};
constexpr int f() {
  auto p = std::make_shared<Entry[]>(0, Entry(2));
  auto q = std::allocate_shared<int[]>(std::allocator<int>{}, 0);
  return p && q && p.use_count() == 1 && q.use_count() == 1 ? 42 : 1;
}
static_assert(f() == 42);
int main() { return f(); }
