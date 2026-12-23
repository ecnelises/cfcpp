/* cf-test
purpose = "Reject static data members of an anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct S {
  union {
    int i;
    static int v; // cf-fail
  };
};
