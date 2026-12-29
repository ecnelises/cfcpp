/* cf-test
purpose = "Require a matching partial specialization for a pointer pattern."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.template.member"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T *>::S { // cf-fail
  T n;
};
int main() { return 42; }
