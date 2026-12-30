/* cf-test
purpose = "An unused packed template cannot carry indeterminate on its class-head."
clauses = ["dcl.attr.indet", "temp.class"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template<class T> struct [[gnu::packed, indeterminate]] A { // cf-fail
  T n;
};
int main() { return 42; }
