/* cf-test
purpose = "A marked qualifier leaves a terminal dependent type name in a new-type-id."
clauses = ["temp.names", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T> int f() {
  auto p = new T::template R<int>::type;
  int v = p->x;
  delete p;
  return v;
}
int main() { return f<X>(); }
