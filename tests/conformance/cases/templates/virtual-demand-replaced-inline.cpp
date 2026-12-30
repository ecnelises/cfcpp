/* cf-test
purpose = "Discard an invalid dependent inline body upon specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return T::bad; }
};
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
