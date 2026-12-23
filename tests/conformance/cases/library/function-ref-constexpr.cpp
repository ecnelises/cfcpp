/* cf-test
purpose = "A constant target can initialize a static constexpr borrowed view"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int f(int x) { return x + 2; }
constexpr std::function_ref<int(int)> r(std::cw<&f>);
int main() { return r(40); }
