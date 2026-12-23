/* cf-test
purpose = "Mutate a local object whose lifetime began within constant evaluation."
clauses = ["expr.const","dcl.stc"]
mode = "run"
result = 42
*/
struct X {
  int n;
  mutable int m;
};
constexpr int f() {
  const X x{39, 2};
  ++x.m;
  return x.n + x.m;
}
static_assert(f() == 42);
int main() { return f(); }
