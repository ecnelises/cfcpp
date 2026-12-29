/* cf-test
purpose = "An alias declaration cannot introduce a nested class for definition."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct X {
  using S = T;
};
template<class T> struct X<T>::S { // cf-fail
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
