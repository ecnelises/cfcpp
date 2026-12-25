/* cf-test
purpose = "An out-of-class definition cannot introduce a default constructor by adding a default argument."
clauses = ["dcl.fct.default", "class.default.ctor"]
mode = "diagnose"
code = "E.param.default"
*/
struct X {
  X(int);
};
X::X(int v = 42) {} // cf-fail
