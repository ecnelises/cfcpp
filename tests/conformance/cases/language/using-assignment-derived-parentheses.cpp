/* cf-test
purpose = "Parenthesizing the operator name preserves ordinary derived lookup."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22}, e{{20}, 45};
  (d.operator=)(e);
  return d.n + d.x - 23;
}
