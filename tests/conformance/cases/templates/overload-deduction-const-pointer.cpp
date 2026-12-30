/* cf-test
purpose = "Accept a top-level const callback pointer."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*const p)(T)) { return p(41); }
int main() { return g(f); }
