/* cf-test
purpose = "Look up a later unscoped enumeration at substitution."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> constexpr auto get() { return T::red; }
enum Color : unsigned { red = 42, blue = 0 };
int main() { return int(get<Color>()); }
