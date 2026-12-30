/* cf-test
purpose = "Deduce through a const reference to an addressed pointer."
clauses = ["temp.deduct.call", "dcl.init.ref"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*const &p)(T)) { return p(41); }
int main() { return g(&f); }
