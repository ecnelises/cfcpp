/* cf-test
purpose = "Keep the identity of an explicitly aligned empty base."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct alignas(8) E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E &e = d;
static_assert(&e == &d);
int main() { return d.x; }
