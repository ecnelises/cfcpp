/* cf-test
purpose = "Mutation of an aggregate-valued mutable member can use assignment."
clauses = ["dcl.type.cv","class.copy.assign"]
mode = "run"
result = 42
*/
struct I {
  int a;
  int b;
};
struct O {
  int n;
  mutable I part;
};
int main() {
  const O o{1, {0, 0}};
  o.part = {20, 21};
  return o.n + o.part.a + o.part.b;
}
