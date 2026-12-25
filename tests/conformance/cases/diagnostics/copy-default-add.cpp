/* cf-test
purpose = "An out-of-class definition cannot introduce a copy constructor by adding a default argument."
clauses = ["dcl.fct.default", "class.copy.ctor"]
mode = "diagnose"
code = "E.param.default"
*/
struct X {
  X(const X&, int);
};
X::X(const X&, int v = 42) {} // cf-fail
