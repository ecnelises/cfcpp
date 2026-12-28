/* cf-test
purpose = "An immediate call returning a base reference preserves its extent inside the derived object."
clauses = ["expr.const", "expr.add", "class.derived"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B : A {
  int m;
};
constexpr B obj{};
constexpr const A *p = &obj;
consteval const A &get() { return obj; }
int main() { return &get() - p == 0 ? 42 : 1; }
