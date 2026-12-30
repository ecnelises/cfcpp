/* cf-test
purpose = "Apply a default through a const-qualified enumeration."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T, class = decltype(T::mark)> int f() { return 42; }
int main() { return f<const F>(); }
