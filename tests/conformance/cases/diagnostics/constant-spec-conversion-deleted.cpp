/* cf-test
purpose = "Reject a selected deleted operator bool in an explicit-specifier."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Flag {
  explicit operator bool() const = delete;
};
struct X {
  explicit(Flag{}) operator int() const; // cf-fail
};
int main() { return 0; }
