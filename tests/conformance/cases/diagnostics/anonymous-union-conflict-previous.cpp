/* cf-test
purpose = "Check conflicting member names at the point of injection."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.conflict"
*/
struct S {
  int i;
  union {
    int i; // cf-fail
    int j;
  };
};
