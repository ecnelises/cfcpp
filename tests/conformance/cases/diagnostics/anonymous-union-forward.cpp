/* cf-test
purpose = "Disallow forward declarations without member declarators."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
    struct E; // cf-fail
    int i;
  };
};
