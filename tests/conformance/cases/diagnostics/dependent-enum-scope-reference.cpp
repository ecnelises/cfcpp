/* cf-test
purpose = "Reject a reference type as an enumeration scope."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> constexpr auto get() { return T::red; } // cf-fail
int main() { return int(get<Color &>()); }
