/* cf-test
purpose = "Instantiate after the definition of the enumeration."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> constexpr auto get() { return T::red; }
enum class Color : unsigned { red = 42, blue = 0 };
int main() { return int(get<Color>()); }
