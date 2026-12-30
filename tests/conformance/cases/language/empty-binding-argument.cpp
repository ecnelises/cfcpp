/* cf-test
purpose = "Bind again to an empty base received as a parameter."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr int f(const E &e, const D &d) {
  auto &r = e;
  return &r == &d ? d.x : 1;
}
constexpr D d{{}, 42};
static_assert(f(d, d) == 42);
int main() { return f(d, d); }
