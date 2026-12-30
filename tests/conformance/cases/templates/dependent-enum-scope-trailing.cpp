/* cf-test
purpose = "Return a scoped enumerator through a dependent trailing return type."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T> auto g() -> decltype(T::mark) { return T::mark; }
int main() { return (int)g<F>(); }
