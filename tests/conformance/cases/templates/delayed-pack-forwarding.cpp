/* cf-test
purpose = "Keep names of expanded function parameters available in the deferred body"
clauses = ["temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> constexpr int g(T... args) { return (args + ... + 0); }
template <class... T> constexpr int f(T... args) { return g(args...); }
int main() { return f(40, 2); }
