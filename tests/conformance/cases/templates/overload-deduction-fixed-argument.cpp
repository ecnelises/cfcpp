/* cf-test
purpose = "Check a fixed parameter while trying overloads."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(int)) { return p(41); }
int main() { return g(f); }
