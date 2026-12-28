/* cf-test
purpose = "Use a template template parameter to name a specialization for destruction."
clauses = ["expr.prim.id.dtor", "temp.arg.template", "temp.dep"]
mode = "run"
result = 42
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
template<template<class> class C, class T> void end(C<T> *p) { p->~C<T>(); }
union U {
  Box<int> b;
  U(int *p) : b{p} {}
  ~U() {}
};
int main() {
  int n = 40;
  U u(&n);
  auto p = &u.b;
  end(p);
  return n;
}
