/* cf-test
purpose = "Bind without reading a mutable member that shares the address."
clauses = ["dcl.ref", "expr.const"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  mutable int x;
};
constexpr D d{{}, 42};
constexpr const E &e = d;
static_assert(&e == &d);
int main() { return d.x; }
