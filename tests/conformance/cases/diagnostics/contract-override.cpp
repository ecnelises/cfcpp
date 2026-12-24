/* cf-test
purpose = "An override is virtual even with no virtual specifier."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.function"
years = [26]
*/
struct X {
  virtual int f();
};
struct Y : X {
  int f() pre(true); // cf-fail
};
