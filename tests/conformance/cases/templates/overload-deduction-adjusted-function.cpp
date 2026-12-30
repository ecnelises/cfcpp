/* cf-test
purpose = "Deduce a function parameter after function-to-pointer adjustment."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T p(T)) { return p(41); }
int main() { return g(f); }
