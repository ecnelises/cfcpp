/* cf-test
purpose = "Each member of a function pointer parameter pack retains its own target"
clauses = ["temp.param","temp.arg.nontype","temp.variadic"]
mode = "run"
result = 42
*/
int a(int n) { return n + 1; }
int b(int n) { return n - 1; }
template <auto... F> int g(int n) { return (F(n) + ...); }
int main() { return g<a, b>(21); }
