/* cf-test
purpose = "Fix the argument type and deduce the matching result."
clauses = ["temp.arg.explicit", "temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class A, class T> int g(T (*p)(A)) { return p(41); }
int main() { return g<int>(f); }
