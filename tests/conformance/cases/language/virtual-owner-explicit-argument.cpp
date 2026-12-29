/* cf-test
purpose = "Preserve explicit template arguments in a virtual call to a later member template."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return p->template work<int>(40); }
};

template<class T> struct Box {

  Hook<Box> h;
  template<class U> int work(U n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
