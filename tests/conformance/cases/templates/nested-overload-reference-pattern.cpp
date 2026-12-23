/* cf-test
purpose = "Deduce a reference type for a nested parameter in partial ordering."
clauses = ["temp.deduct.partial","temp.func.order"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct W {};
template <class T> int f(W<T>) { return 1; }
template <class T> int f(W<T &&>) { return 42; }
int main() { return f(W<int &&>{}); }
