/* cf-test
purpose = "Do not initialize two variants of the same anonymous union."
clauses = ["class.union.anon","class.base.init"]
mode = "diagnose"
code = "E.union.initializer"
*/
struct S {
  union {
    int i;
    int j;
  };
  S() : i(1), j(2) {} // cf-fail
};
