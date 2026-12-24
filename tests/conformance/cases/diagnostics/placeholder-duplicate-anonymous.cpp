/* cf-test
purpose = "Exclude a member of an anonymous union."
clauses = ["basic.scope.scope", "class.union.anon"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
struct X {
  union {
    int _;
    long _; // cf-fail
  };
};
