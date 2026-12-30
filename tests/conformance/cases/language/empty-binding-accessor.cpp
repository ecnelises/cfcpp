/* cf-test
purpose = "Bind to a reference returned by a derived class accessor."
clauses = ["dcl.ref", "class.derived"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
  constexpr E &get() { return *this; }
};
constexpr int f() {
  D d{{}, 42};
  auto &r = d.get();
  return &r == &d ? d.x : 1;
}
static_assert(f() == 42);
int main() { return f(); }
