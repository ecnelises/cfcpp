/* cf-test
purpose = "A member defaulted on its first declaration cannot carry contract specifiers."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.function"
years = [26]
*/
struct X {
  X() pre(true) = default; // cf-fail
};
