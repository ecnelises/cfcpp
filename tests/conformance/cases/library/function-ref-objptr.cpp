/* cf-test
purpose = "A constant view can bind a member pointer to a static object address"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct F {
  int n;
};
constexpr F value{42};
constexpr std::function_ref<int() const> view(std::cw<&F::n>, &value);
int main() { return view(); }
