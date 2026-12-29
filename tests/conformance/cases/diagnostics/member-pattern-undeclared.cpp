/* cf-test
purpose = "Require an earlier nested class declaration."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct X {};
template<class T> struct X<T>::S { // cf-fail
  T n;
};
int main() { return 42; }
