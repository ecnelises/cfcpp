/* cf-test
purpose = "Require the outer specialization head for a concrete class instance."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  template<class U> static constexpr int n = 0;
};
template<class V> constexpr int S<char>::n<V *> = 42; // cf-fail
int main() { return S<char>::n<int *>; }
