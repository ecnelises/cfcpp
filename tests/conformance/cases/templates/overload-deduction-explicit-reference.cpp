/* cf-test
purpose = "Apply a fixed result to a function reference."
clauses = ["temp.arg.explicit", "dcl.init.ref"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class T> int g(R (&p)(T)) { return p(41); }
int main() { return g<int>(f); }
