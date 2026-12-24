/* cf-test
purpose = "Deduce a parameter pack with a trailing attribute."
clauses = ["temp.deduct.call", "temp.variadic"]
mode = "run"
result = 42
*/
template <class... T> int f(T... args [[maybe_unused]]) { return (args + ...); }
int main() { return f(12, 18, 12); }
