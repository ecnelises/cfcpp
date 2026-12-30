/* cf-test
purpose = "Use an unscoped enumerator qualified by a template parameter."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum F { mark = 42 };
template<class T> int g() { return int(T::mark); }
int main() { return g<F>(); }
