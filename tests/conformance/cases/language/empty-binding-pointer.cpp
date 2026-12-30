/* cf-test
purpose = "Recover an empty base from a constant pointer initializer."
clauses = ["dcl.ref", "conv.ptr"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr auto p = static_cast<const E *>(&d);
constexpr auto &r = *p;
static_assert(&r == p);
int main() { return d.x; }
