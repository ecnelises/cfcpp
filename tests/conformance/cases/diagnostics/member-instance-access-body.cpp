/* cf-test
purpose = "Access checking resumes within the body of an explicit member template specialization."
clauses = ["temp.spec", "temp.expl.spec", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Key { using Word = int; };
struct S {
  template<class T> T f(T n) { return n; }
};
template<> int S::f<int>(int n) {
  Key::Word value = n; // cf-fail
  return value;
}
