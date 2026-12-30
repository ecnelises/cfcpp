/* cf-test
purpose = "Bind an intervening virtual call to a declared specialization defined later in the unit."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return T::absent; }
  virtual int g() { return f(); }
};
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f();
int main() {
  S<int> s;
  return s.g();
}
template<> int S<int>::f() { return 42; }
