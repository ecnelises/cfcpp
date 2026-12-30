/* cf-test
purpose = "Respect an explicit instantiation definition of the virtual member."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int S<T>::f() { return 1; }
template int S<int>::f();
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
