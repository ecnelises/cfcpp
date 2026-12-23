/* cf-test
purpose = "A constant constructor retains its active member when the image is reloaded"
clauses = ["class.union","basic.life","class.base.init"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union V {
  int i;
  double d;
  constexpr V() : d(42.) {}
  constexpr ~V() {}
};
constexpr V u;
int main() {
  return u.i; // cf-fail
}
