/* cf-test
purpose = "Constructor templates constrained on a deduced type participate in trait queries and argument conversion."
clauses = ["meta.rel","meta.unary.prop","over.match.ctor","over.match.copy"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Value {
    int n;
    template<class T> requires (std::is_integral_v<T>)
    Value(T x) noexcept : n(x) {}
};
static_assert(std::is_nothrow_constructible_v<Value, int>);
static_assert(std::is_convertible_v<int, Value>);
static_assert(!std::is_constructible_v<Value, double>);
static_assert(!std::is_convertible_v<double, Value>);
int read(Value a) { return a.n; }
int main() { return read(42); }
