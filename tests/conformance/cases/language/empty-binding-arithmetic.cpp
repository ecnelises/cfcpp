/* cf-test
purpose = "Move back to an empty base from its past-the-end position."
clauses = ["dcl.ref", "expr.add"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E *p = static_cast<const E *>(&d) + 1;
constexpr const E &e = *(p - 1);
static_assert(&e == &d);
int main() { return d.x; }
