/* cf-test
purpose = "Check an unused namespace-scope parameter conversion without requiring the definition of the pointee."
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
int use(Handle<Forward> = nullptr);
int main() { return 42; }
