/* cf-test
purpose = "Apply a default naming an unscoped enumerator."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum F { mark = 42 };
template<class T, class U = decltype(T::mark)> int g() { return 42; }
int main() { return g<F>(); }
