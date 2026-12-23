/* cf-test
purpose = "A pointer to const can itself be a mutable data member."
clauses = ["dcl.stc","dcl.ptr"]
mode = "run"
result = 42
*/
struct S {
  mutable const int *p;
};
int main() {
  int x = 42;
  const S s{};
  s.p = &x;
  return *s.p;
}
