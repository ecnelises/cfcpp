/* cf-test
purpose = "Preserve a pointer-to-member alias through compatible qualification changes"
clauses = ["dcl.init.ref","conv.qual"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int m;
};
int main() {
  X x{1, 42};
  int X::*p = &X::n;
  const int X::*const &r = p;
  p = &X::m;
  return x.*r;
}
