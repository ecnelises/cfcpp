/* cf-test
purpose = "A qualified union template cannot be redeclared with the class key."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class> union B {};
template<class T> struct X {
  template<class U> friend class ::B; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
