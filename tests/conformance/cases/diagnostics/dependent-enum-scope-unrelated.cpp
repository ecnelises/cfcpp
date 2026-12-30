/* cf-test
purpose = "Do not fall back to an enumerator from a different scope."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum class B { blue = 1 };
enum Color : unsigned { red = 42, blue = 0 };
template<class T> constexpr auto get() { return T::red; } // cf-fail
int main() { return int(get<B>()); }
