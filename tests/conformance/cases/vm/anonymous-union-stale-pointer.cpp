/* cf-test
purpose = "Retain activity checks on an escaped pointer after a member switch."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct S {
  union {
    int a;
    int b;
  };
};
int main() {
  S s;
  s.a = 42;
  auto *p = &s.a;
  s.b = 1;
  return *p; // cf-fail
}
