/* cf-test
purpose = "Reject a closure type within a default member initializer."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
    int i = []() { return 42; }(); // cf-fail
    long l;
  };
};
