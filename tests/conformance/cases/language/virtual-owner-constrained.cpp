/* cf-test
purpose = "Satisfy a constraint on a later member template in a dependent override."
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
  template<class U>
  int work(U n)
    requires(sizeof(U) == 4)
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
