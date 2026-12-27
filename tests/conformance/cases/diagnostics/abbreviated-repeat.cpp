/* cf-test
purpose = "A class cannot declare the same abbreviated member template twice."
clauses = ["class.mem", "temp.mem", "dcl.fct"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct Value {
  int read(auto a);
  int read(auto b); // cf-fail
};
