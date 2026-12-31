/* cf-test
purpose = "An unused converting constructor in a member default argument can retain a forward-declared type."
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
  Handle<Forward> saved;
};
int main() { return 42; }
