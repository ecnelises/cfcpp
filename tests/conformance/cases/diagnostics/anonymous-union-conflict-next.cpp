/* cf-test
purpose = "Check redeclaration after injection into the containing class."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.conflict"
*/
struct S {
  union {
    int i;
    int j;
  };
  int i; // cf-fail
};
