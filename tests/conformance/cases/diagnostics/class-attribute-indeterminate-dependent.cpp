/* cf-test
purpose = "Check the class attribute independently of dependent alignment."
clauses = ["dcl.attr.indet", "dcl.align"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template<class T> struct alignas(T) [[indeterminate]] A { // cf-fail
  T n;
};
int main() { return 42; }
