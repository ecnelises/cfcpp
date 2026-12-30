/* cf-test
purpose = "Form the address of a mutable inherited member."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct B {
  mutable int n;
  int k;
};
struct D : B {
  int more;
};
constexpr D d{{10, 31}, 1};
constexpr int *p = &d.n;
int main() {
  *p += 1;
  return *p + d.k;
}
