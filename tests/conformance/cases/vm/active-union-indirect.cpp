/* cf-test
purpose = "Keep member identity across a pointer argument in a separate function"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
int pick(int *i) {
  return *i; // cf-fail
}
int main() {
  U u{.b = 41};
  return pick(&u.a);
}
