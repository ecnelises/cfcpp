/* cf-test
purpose = "A raw pointer to data member cannot serve as a borrowed function object"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
};
static_assert(!std::is_constructible_v<std::function_ref<int(X &)>, int X::*>);
int main() { return 42; }
