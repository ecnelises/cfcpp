/* cf-test
purpose = "A missing value in a trailing decltype leaves the fallback overload."
clauses = ["temp.res", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> auto f(T t) -> decltype(T::v) { return T::v; }
int f(...) { return 42; }
struct A {};
int main() { return f(A{}); }
