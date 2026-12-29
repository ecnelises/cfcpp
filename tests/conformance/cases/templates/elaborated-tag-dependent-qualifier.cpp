/* cf-test
purpose = "Resolve the nested class named after a dependent qualifier."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct T::S *p;
};
struct Y {
  struct S {
    int i;
  };
};
int main() {
  Y::S s{42};
  X<Y> x{&s};
  return x.p->i;
}
