/* cf-test
purpose = "A later member template can supply a default constant argument to an override."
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

  Hook<Box> h;
  template<class U, int V = 2> int work(U n) { return n + V; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
