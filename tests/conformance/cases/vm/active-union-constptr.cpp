/* cf-test
purpose = "Preserve an inactive member selection in a relocated constant pointer"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
constexpr U x{42};
constexpr auto p = &x.b;
int main() {
  return *p; // cf-fail
}
