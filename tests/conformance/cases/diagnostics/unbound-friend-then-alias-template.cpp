/* cf-test
purpose = "An alias template cannot define the primary declared by a class specialization."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class> friend struct R;
};
X<int> x;
template<class> using R = int; // cf-fail
int main() { return 42; }
