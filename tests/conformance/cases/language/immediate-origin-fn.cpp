/* cf-test
purpose = "Retain a non-immediate function pointer or reference returned by a direct immediate call."
clauses = ["expr.const", "expr.call", "conv.func"]
mode = "run"
result = 42
*/
constexpr int f() { return 42; }
consteval auto get() { return f; }
consteval auto &ref() { return f; }
int main() { return get() == &ref() ? ref()() : 1; }
