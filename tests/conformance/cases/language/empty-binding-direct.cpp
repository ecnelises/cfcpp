/* cf-test
purpose = "Bind a named namespace-scope reference to an empty base."
clauses = ["dcl.ref", "class.derived"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E &e = d;
static_assert(&e == static_cast<const E *>(&d));
int main() { return d.x; }
