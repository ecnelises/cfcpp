/* cf-test
purpose = "Apply a default template argument naming a scoped enumerator."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T, class U = decltype(T::mark)> int g() { return 42; }
int main() { return g<F>(); }
