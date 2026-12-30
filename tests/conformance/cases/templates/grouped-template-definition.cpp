/* cf-test
purpose = "Redeclare with parentheses and a renamed type parameter."
clauses = ["temp.fct", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> T f(T x);
template<class U> U(f)(U x) { return x; }
int main() { return f(42); }
