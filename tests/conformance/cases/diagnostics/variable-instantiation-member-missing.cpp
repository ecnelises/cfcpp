/* cf-test
purpose = "A non-inline member declaration alone does not supply a definition."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
struct X {
  template<class T> static T v;
};
template int X::v<int>; // cf-fail
int main() { return 42; }
