/* cf-test
purpose = "Use a default for an ambiguous set."
clauses = ["temp.deduct.type", "temp.param"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T = int> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
