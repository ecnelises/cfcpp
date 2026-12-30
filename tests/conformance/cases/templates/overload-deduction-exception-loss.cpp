/* cf-test
purpose = "Allow loss of noexcept after successful deduction."
clauses = ["temp.deduct.type", "conv.fctptr"]
mode = "run"
result = 42
*/
int f(int x) noexcept { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
