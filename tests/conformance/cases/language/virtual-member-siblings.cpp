/* cf-test
purpose = "Keep the lookup environment of each dependent override separate"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Observer {
  virtual int read() { return T::answer(); }
};
struct A {
  Observer<A> o;
  static int answer() { return 42; }
};
struct B {
  Observer<B> o;
  static int answer() { return 6; }
};
int main() {
  A a;
  B b;
  return a.o.read() == 42 && b.o.read() == 6 ? 42 : 1;
}
