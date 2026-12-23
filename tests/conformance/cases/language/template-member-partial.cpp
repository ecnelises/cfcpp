/* cf-test
purpose = "Associate an out-of-class definition with the matching partial specialization."
clauses = ["temp.mem.func","temp.class.spec.mfunc"]
mode = "run"
result = 42
[cxx23]
clauses = ["temp.mem.func","temp.spec.partial.member"]
[cxx26]
clauses = ["temp.mem.func","temp.spec.partial.member"]
*/
template <class T> struct S;
template <class T> struct S<T *> {
  int f();
};
template <class T> int S<T *>::f() { return 42; }
int main() {
  S<int *> s;
  return s.f();
}
