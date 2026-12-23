/* cf-test
purpose = "Designating one member does not activate a sibling."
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
  S s{.b = 42};
  return s.a; // cf-fail
}
