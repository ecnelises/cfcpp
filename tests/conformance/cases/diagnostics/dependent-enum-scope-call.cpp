/* cf-test
purpose = "Reject calling an enumerator."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.sema"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> int f() { return T::red(); } // cf-fail
int main() { return f<Color>(); }
