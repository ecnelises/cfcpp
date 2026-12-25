/* cf-test
purpose = "A template specialization inherits noreturn from the first declaration"
clauses = ["dcl.attr.noreturn", "temp.over.link"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
*/
template <class T> [[noreturn]] void f(T);
template <class T> void f(T) {
  return; // cf-fail
}
int main() { f(0); }
