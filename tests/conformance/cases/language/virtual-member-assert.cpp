/* cf-test
purpose = "Check the size of a specialization before its virtual bodies are needed"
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
  static_assert(sizeof(Observer<A>) > 0);
};
int main() {
  A a;
  return a.o.read();
}
