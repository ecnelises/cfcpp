/* cf-test
purpose = "Use a decltype-specifier as the explicitly supplied result."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<decltype(0)>(f); }
