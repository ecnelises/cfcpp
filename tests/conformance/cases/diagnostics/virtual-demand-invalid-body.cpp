/* cf-test
purpose = "Diagnose a dependent error in the virtual definition actually selected."
clauses = ["temp.inst", "class.virtual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  virtual int f();
};
static_assert(sizeof(S<int>) > 0);
template<class T> int S<T>::f() { return T::bad; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
