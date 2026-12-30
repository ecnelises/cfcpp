/* cf-test
purpose = "Evaluate a qualified enumerator in a constant expression."
clauses = ["basic.lookup.qual", "expr.const"]
mode = "run"
result = 42
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> constexpr auto get() { return T::red; }
static_assert(get<Color>() == Color::red);
int main() { return int(get<Color>()); }
