/* cf-test
purpose = "Deduce a two-element parameter pack from the selected function."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
int f(int x, long y) { return x + y; }
void f(int);
template<class... Ts> int g(int (*p)(Ts...)) { return p(40, 2); }
int main() { return g(f); }
