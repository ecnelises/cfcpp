/* cf-test
purpose = "Diagnose an unsatisfied constraint after a later member template is found."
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
  template<class U>
  int work(U n)
    requires(sizeof(U) == 1)
  {
    return n + 2;
  }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
