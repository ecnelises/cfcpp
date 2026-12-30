/* cf-test
purpose = "Resolve through a namespace-qualified type alias."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace X {
enum class Color { red = 42 };
}
using Color = X::Color;
template<class T> constexpr auto get() { return T::red; }
int main() { return int(get<Color>()); }
