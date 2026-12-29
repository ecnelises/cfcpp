/* cf-test
purpose = "An introduced pack does not match a single type parameter of the granting class."
clauses = ["temp.friend", "temp.over.link", "temp.variadic"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class...> friend struct ::X; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 1; }
