/* cf-test
purpose = "Discard just the overload with a missing enumerator."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class E { a = 42 };
enum class F { b = 0 };
template<class T, class = decltype(T::a)> int f(T) { return 40; }
int f(...) { return 2; }
int main() { return f(E{}) + f(F{}); }
