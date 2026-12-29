/* cf-test
purpose = "Preserve the definition supplied in the primary template."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X {
  struct S {
    T n;
  };
};
template<class T> struct X<T>::S { // cf-fail
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
