/* cf-test
purpose = "A static constexpr function object can be borrowed in a constant initializer"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct F {
  int n;
  constexpr int operator()() const { return n; }
};
constexpr F f{42};
constexpr std::function_ref<int() const> view(f);
int main() { return view(); }
