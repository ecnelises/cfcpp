/* cf-test
purpose = "A dependent missing call in a trailing return type removes a candidate."
clauses = ["temp.res", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> auto f(T t) -> decltype(T::go(t)) { return T::go(t); }
int f(...) { return 42; }
struct A {};
int main() { return f(A{}); }
