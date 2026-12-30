/* cf-test
purpose = "Reject increment of a scoped enumerator."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.type.modify"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> int f() { return int(T::red++); } // cf-fail
int main() { return f<Color>(); }
