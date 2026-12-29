/* cf-test
purpose = "Preserve private access inside a separately defined class."
clauses = ["class.nest"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
private:
  int n = 42;
};
int main() {
  X<int>::S s;
  return s.n; // cf-fail
}
