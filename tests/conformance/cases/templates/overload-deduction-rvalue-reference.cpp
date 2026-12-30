/* cf-test
purpose = "Deduce a function rvalue reference from the overloaded function name."
clauses = ["temp.deduct.call", "dcl.init.ref"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (&&p)(T)) { return p(41); }
int main() { return g(f); }
