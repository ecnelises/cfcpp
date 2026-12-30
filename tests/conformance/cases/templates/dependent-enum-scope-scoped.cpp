/* cf-test
purpose = "Access a scoped enumerator through a substituted type parameter."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T> int g() { return int(T::mark); }
int main() { return g<F>(); }
