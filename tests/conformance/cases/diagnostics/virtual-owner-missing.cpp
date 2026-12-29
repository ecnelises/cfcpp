/* cf-test
purpose = "Report an actually missing member after completing the outer class."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override {
    return p->work(40); // cf-fail
  }
};

template<class T> struct Box {

  Hook<Box> h;
  int other(int n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
