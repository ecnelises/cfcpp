/* cf-test
purpose = "Argument-dependent lookup sees the friend defined by a pointer's pointee."
clauses = ["temp.inst","basic.lookup.argdep"]
mode = "run"
result = 42
*/
template <class T> struct A {
  friend int f(A *) { return 42; }
};
int main() { return f(static_cast<A<int> *>(nullptr)); }
