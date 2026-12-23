/* cf-test
purpose = "Reading an adjacent immutable field is a valid constant expression."
clauses = ["class.bit","expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n : 6;
  mutable int m : 3;
};
constexpr X q{21, 1};
static_assert(q.n == 21);
int main() {
  q.m = 2;
  return q.n * q.m;
}
