/* cf-test
purpose = "A function designator decays to a function pointer and is callable in a constant expression"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
constexpr int add(int n) { return n + 1; }
template <auto f> constexpr int g(int n) { return f(n); }
static_assert(g<add>(41) == 42);
int main() { return g<add>(41); }
