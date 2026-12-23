/* cf-test
purpose = "Reject a nested type definition within the anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct S {
  union {
    struct X { // cf-fail
      int i;
    } x;
    double d;
  };
};
