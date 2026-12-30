/* cf-test
purpose = "Combine an explicit result with matching deductions from a later argument."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class T> int g(R (*p)(T), T value) { return p(value); }
int main() { return g<int>(f, 41); }
