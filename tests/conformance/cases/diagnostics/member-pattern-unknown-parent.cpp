/* cf-test
purpose = "Require the intermediate class in a qualified definition."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::U::S { // cf-fail
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
