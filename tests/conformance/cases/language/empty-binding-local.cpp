/* cf-test
purpose = "Bind a local reference to an empty base."
clauses = ["dcl.ref", "class.derived"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr int f() {
  D d{{}, 42};
  E &r = d;
  return &r == &d ? d.x : 1;
}
static_assert(f() == 42);
int main() { return f(); }
