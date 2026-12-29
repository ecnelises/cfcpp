/* cf-test
purpose = "A qualified template member type must already exist."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {}
template<class T> struct X {
  struct N::Y *p; // cf-fail
};
X<int> x;
int main() { return 42; }
