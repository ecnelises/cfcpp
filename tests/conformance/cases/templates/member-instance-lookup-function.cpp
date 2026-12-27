/* cf-test
purpose = "A written function template argument is looked up in the declaration context even if a preceding template parameter has the same name."
clauses = ["temp.spec", "temp.expl.spec", "temp.arg.type"]
mode = "run"
result = 42
*/
using T = long;
template<class T, class U> int f(T, U) { return 1; }
template<> int f<int, T>(int n, long) { return n; }
int main() { return f(41, 0L) + f(2, 0); }
