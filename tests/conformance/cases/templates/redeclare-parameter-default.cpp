/* cf-test
purpose = "The first declaration supplies the default function argument."
clauses = ["temp.over.link","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int sum(T x, T y = 2);
template <class U> int sum(U a, U b) { return a + b; }
int main() { return sum(40); }
