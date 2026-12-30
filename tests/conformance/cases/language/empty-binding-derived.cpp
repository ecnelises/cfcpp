/* cf-test
purpose = "Downcast the reference to its original complete object."
clauses = ["dcl.ref", "expr.static.cast"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E &r = d;
constexpr const D &s = static_cast<const D &>(r);
static_assert(&s == &d);
int main() { return s.x; }
