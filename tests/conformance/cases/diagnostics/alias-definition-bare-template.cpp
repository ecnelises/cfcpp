/* cf-test
purpose = "Reject a class template name without its arguments."
clauses = ["dcl.typedef", "dcl.type.class.deduct"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
template<class T> struct B {
  T x;
};
using X = B; // cf-fail
int main() { return 42; }
