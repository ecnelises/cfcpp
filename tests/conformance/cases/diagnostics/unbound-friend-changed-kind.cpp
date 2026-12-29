/* cf-test
purpose = "A later namespace declaration cannot change a type parameter to a constant parameter."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class> friend struct R;
};
template<int> struct R {}; // cf-fail
int main() { return 42; }
