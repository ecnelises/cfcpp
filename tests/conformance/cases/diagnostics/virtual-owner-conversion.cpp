/* cf-test
purpose = "Completing the class must not hide bad arguments to a member call in a virtual function."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "diagnose"
code = "E.overload.none"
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
  int work(int *n) { return 1; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
