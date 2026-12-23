/* cf-test
purpose = "Forbid function declarations within an anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
    int i;
    void f(); // cf-fail
  };
};
