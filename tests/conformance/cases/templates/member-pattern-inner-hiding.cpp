/* cf-test
purpose = "A local class declaration can hide an outer alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {};
template<class T> struct X {
  using S = ::S;
  template<class Y> struct B {
    struct S {};
    struct S *p;
  };
};
int main() { return 42; }
