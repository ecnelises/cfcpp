/* cf-test
purpose = "A qualified elaborated type cannot introduce a tag."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {}
struct A {
  class N::S *p; // cf-fail
};
int main() { return 42; }
