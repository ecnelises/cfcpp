/* cf-test
purpose = "Check the fixed argument inside a callback alias."
clauses = ["temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class T> using P = T (*)(int);
template<class T> int g(P<T> p) { return p(41); }
int main() { return g(f); }
