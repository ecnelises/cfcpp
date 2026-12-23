/* cf-test
purpose = "Reject decomposition of a class with an anonymous union member."
clauses = ["class.union.anon","dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.anonymous"
*/
struct S {
  union {
    int i;
    int j;
  };
};
int f() {
  S x{.i = 1};
  auto [a] = x; // cf-fail
  return 0;
}
