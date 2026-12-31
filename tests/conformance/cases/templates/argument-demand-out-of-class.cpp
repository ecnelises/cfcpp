/* cf-test
purpose = "Share the checked default argument with an out-of-class constructor definition."
clauses = ["temp.inst", "dcl.fct.default", "class.conv.ctor"]
mode = "run"
result = 42
*/
template<class T> struct Handle {
  T *p;
  Handle(T *q) : p(q) {
    if (p) p->retain();
  }
  ~Handle() {
    if (p) p->release();
  }
};
struct Forward;
struct Pass {
  Pass(Handle<Forward> fs = nullptr);
};
struct Forward {
  void retain() {}
  void release() {}
};Pass::Pass(Handle<Forward> fs) {}
int main() { Pass use; return 42; }
