/* cf-test
purpose = "Choose the deduced template over a non-matching ordinary candidate."
clauses = ["temp.deduct.call", "over.match.best"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int g(void (*)()) { return 1; }
int main() { return g(f); }
