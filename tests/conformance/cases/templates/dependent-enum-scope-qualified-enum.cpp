/* cf-test
purpose = "Use the unqualified enumeration scope for a cv-qualified type argument."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> constexpr auto get() { return T::red; }
int main() { return int(get<const volatile Color>()); }
