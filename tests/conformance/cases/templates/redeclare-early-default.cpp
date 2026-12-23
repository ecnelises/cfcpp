/* cf-test
purpose = "A call before the definition uses the already visible default argument."
clauses = ["temp.over.link","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T x, int y = 2);
int main() { return f(40); }
template <class U> int f(U a, int b) { return a + b; }
