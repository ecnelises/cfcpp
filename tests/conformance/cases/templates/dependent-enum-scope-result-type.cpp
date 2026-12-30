/* cf-test
purpose = "Return the unscoped enum value as its own enumeration type."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum F { mark = 42 };
template<class T> T f() { return T::mark; }
int main() { return f<F>(); }
