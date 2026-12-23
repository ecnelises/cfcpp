/* cf-test
purpose = "Reject type alias declarations in an anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct S {
  union {
    using I = int; // cf-fail
    I i;
  };
};
