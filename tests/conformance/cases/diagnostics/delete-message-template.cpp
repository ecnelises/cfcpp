/* cf-test
purpose = "Select and diagnose a deleted function template specialization"
clauses = ["dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
years = [26]
*/
template <class T> void f(T) = delete("not callable");
int main() {
  f(0); // cf-fail
}
