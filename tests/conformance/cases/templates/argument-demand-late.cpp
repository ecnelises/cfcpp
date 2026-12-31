/* cf-test
purpose = "A default argument used before completion can instantiate its runtime constructor at the final point."
clauses = ["temp.inst", "dcl.fct.default", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct Handle {
  Handle(T *p) { if (p) p->retain(); }
};
struct Forward;
int run(Handle<Forward> = nullptr) { return 42; }
int call() { return run(); }
struct Forward {
  void retain() {}
  void release() {}
};
int main() { return call(); }
