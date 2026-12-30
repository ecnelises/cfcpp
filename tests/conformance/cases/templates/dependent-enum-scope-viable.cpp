/* cf-test
purpose = "Choose the template over an ellipsis when its default is valid."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T, class U = decltype(T::mark)> int g(T) { return 42; }
int g(...) { return 1; }
int main() { return g(F{}); }
