/* cf-test
purpose = "Reject a missing enumerator."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> int f() { return int(T::white); } // cf-fail
int main() { return f<Color>(); }
