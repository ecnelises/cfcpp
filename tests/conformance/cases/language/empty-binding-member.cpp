/* cf-test
purpose = "Preserve the base pointer of a reference member in a constant aggregate."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
struct R {
  const E &ref;
};
constexpr D d{{}, 42};
constexpr R r{d};
static_assert(&r.ref == static_cast<const E *>(&d));
int main() { return d.x; }
