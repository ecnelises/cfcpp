/* cf-test
purpose = "Use the deduced element of a pointer partial specialization."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class A> struct M;
template<class X> struct M<X *> {
  int f() { return X{}.n; }
};
struct O {
  M<T *> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
