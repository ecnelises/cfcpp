/* cf-test
purpose = "Override a later default after matching a fixed result."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class A = char> int g(R (*p)(A)) { return p(41); }
int main() { return g<int>(f); }
