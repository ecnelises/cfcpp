/* cf-test
purpose = "A virtual function cannot have contract specifiers."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.function"
years = [26]
*/
struct X {
  virtual int f() pre(true); // cf-fail
};
