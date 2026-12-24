/* cf-test
purpose = "Use an explicit variable template argument of a function."
clauses = ["temp.arg.template", "temp.arg.explicit"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int value = 42;
template <template <class> auto V> constexpr int f() { return V<int>; }
static_assert(f<value>() == 42);
int main() { return f<value>(); }
