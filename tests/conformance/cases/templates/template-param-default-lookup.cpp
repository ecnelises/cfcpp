/* cf-test
purpose = "Look up a default in the namespace that declares the parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
namespace A {
using T = long long;
template <template <class = T> auto V> struct Test {
  int f() { return V<> + 34; }
};
} // namespace A
template <class U> constexpr int n = sizeof(U);
int main() { return A::Test<n>{}.f(); }
