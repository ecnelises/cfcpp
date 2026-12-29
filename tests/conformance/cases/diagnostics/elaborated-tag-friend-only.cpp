/* cf-test
purpose = "A friend declaration alone is invisible to ordinary lookup."
clauses = ["dcl.type.elab", "class.friend"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct X {
  friend class S;
};
S *q; // cf-fail
int main() { return 42; }
