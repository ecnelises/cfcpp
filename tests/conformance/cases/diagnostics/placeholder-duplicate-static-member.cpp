/* cf-test
purpose = "Disallow a later static data member."
clauses = ["basic.scope.scope", "class.static.data"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
struct X {
  int _;
  static int _; // cf-fail
};
