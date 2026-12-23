/* cf-test
purpose = "Allow assignment to a mutable field of a constant-initialized static object."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct Q {
  int n;
  mutable int m;
};
static const Q q{41, 0};
int main() {
  ++q.m;
  return q.n + q.m;
}
