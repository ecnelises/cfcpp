/* cf-test
purpose = "Disallow a nested enumeration definition."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
    enum E { n = 42 } e; // cf-fail
    int i;
  };
};
