/* cf-test
purpose = "Allow a mutable field write on an automatic const object."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct Q {
  int n;
  mutable int m;
};
int main() {
  const Q q{41, 0};
  ++q.m;
  return q.n + q.m;
}
