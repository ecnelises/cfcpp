/* cf-test
purpose = "A qualified friend referring to the enclosing primary still needs matching parameters."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<int> friend struct ::X; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 1; }
