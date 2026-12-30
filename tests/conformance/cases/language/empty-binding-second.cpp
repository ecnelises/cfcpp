/* cf-test
purpose = "Preserve the identity of a second distinct empty base."
clauses = ["dcl.ref", "class.derived"]
mode = "run"
result = 42
*/
struct E {};
struct F {};
struct D : E, F {
  int x;
};
constexpr D d{{}, {}, 42};
constexpr const F &f = d;
static_assert(&f == &d);
int main() { return d.x; }
