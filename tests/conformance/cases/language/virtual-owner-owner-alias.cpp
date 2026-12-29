/* cf-test
purpose = "A template argument alias of the injected name identifies the enclosing virtual callback target."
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
  using This = Box;
  Hook<This> h;
  int work(T n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
