/* cf-test
purpose = "Bind by position through a common base class."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct B {
  int _, _;
};
struct D : B {};
int main() {
  D d{{6, 7}};
  auto &[a, b] = d;
  return a * b;
}
