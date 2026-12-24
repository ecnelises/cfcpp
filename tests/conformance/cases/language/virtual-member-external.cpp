/* cf-test
purpose = "Resolve an out-of-class definition after a dependent virtual use"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template <class T> struct Inner : Base {
  T *t;
  int run() override { return t->work(40); }
};
template <class T> struct Outer {
  Inner<Outer> i;
  int work(int n);
};
template <class T> int Outer<T>::work(int n) { return n + 2; }
int main() {
  Outer<int> a;
  a.i.t = &a;
  Base *p = &a.i;
  return p->run();
}
