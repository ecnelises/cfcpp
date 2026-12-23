/* cf-test
purpose = "Keep variant identity through a runtime pointer-to-member parameter."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct S {
  int h;
  union {
    int a;
    int b;
  };
};
int read(S &x, int S::*p) { return x.*p; } // cf-fail
int main() {
  S s{.h = 1, .b = 42};
  return read(s, &S::a);
}
