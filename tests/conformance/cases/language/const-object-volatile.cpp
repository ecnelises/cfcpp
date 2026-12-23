/* cf-test
purpose = "Allow volatile-qualified mutable fields to be read and written."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct S {
  mutable volatile int n;
};
int main() {
  const S s{1};
  s.n = 42;
  return s.n;
}
