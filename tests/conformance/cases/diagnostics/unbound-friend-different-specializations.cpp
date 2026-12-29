/* cf-test
purpose = "Separate grants producing different constant parameter types conflict."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<T> friend struct F; // cf-fail
};
X<int> x;
X<long> y;
int main() { return 42; }
