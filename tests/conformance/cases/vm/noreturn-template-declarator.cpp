/* cf-test
purpose = "An attribute following a function template name appertains to the function"
clauses = ["dcl.attr.noreturn", "dcl.attr.grammar"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
*/
template<class T> void f [[noreturn]] (T) {
  return; // cf-fail
}
int main() { f(0); }
