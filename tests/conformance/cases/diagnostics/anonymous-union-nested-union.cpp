/* cf-test
purpose = "An anonymous union cannot itself contain another anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct S {
  union {
    union { // cf-fail
      int i;
      double d;
    };
    float f;
  };
};
