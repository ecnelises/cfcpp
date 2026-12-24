/* cf-test
purpose = "Treat an invalid dependent binary operator in a return type as substitution failure."
clauses = ["temp.deduct", "over.match"]
mode = "run"
result = 42
*/
struct X {};
template <class T> auto sum(T x) -> decltype(x + x) { return x + x; }
int sum(...) { return 2; }
int main() { return sum(X{}) + sum(20); }
