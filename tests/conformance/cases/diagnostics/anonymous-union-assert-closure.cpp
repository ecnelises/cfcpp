/* cf-test
purpose = "Reject a closure type inside a permitted static assertion."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
    static_assert([] { return true; }()); // cf-fail
    int i;
  };
};
