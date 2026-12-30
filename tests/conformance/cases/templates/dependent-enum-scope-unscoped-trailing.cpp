/* cf-test
purpose = "Preserve unscoped enum type in a trailing return type."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum F { mark = 42 };
template<class T> auto g() -> decltype(T::mark) { return T::mark; }
int main() { return (int)g<F>(); }
