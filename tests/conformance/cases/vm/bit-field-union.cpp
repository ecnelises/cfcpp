/* cf-test
purpose = "Access to another member of a union is invalid even when both members are bit-fields."
clauses = ["class.bit","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  unsigned x : 3, y : 5;
};
int main() {
  U u{2};
  return u.y; // cf-fail
}
