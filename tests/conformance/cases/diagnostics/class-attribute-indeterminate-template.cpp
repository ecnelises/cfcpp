/* cf-test
purpose = "Check the class attribute before template instantiation."
clauses = ["dcl.attr.indet", "temp.class"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template<class T> struct [[indeterminate]] A { // cf-fail
  T n;
};
int main() { return 42; }
