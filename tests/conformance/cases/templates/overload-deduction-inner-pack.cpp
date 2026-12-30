/* cf-test
purpose = "Deduce a callback parameter pack using the matching fixed return."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class... Ts> int g(int (*p)(Ts...)) { return p(41); }
int main() { return g(f); }
