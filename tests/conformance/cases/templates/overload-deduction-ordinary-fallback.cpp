/* cf-test
purpose = "Leave an ordinary candidate viable after failed template deduction."
clauses = ["temp.deduct.type", "over.match.best"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int g(int (*)(int)) { return 42; }
int main() { return g(f); }
