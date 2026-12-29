/* cf-test
purpose = "Following multiple aliases to the outer type must not force a virtual body early."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return p->work(40); }
};

template<class T> struct Box {
  using This = Box<T>;
  using Q = This;
  Hook<Q> h;
  int work(T n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
