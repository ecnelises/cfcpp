/* cf-test
purpose = "Introduce a namespace tag from the nested member definition."
clauses = ["class.nest", "dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class U> struct X<U>::S {
  struct R *r;
};
R *q;
struct R {
  int n;
};
int main() {
  R r{42};
  X<void>::S s{&r};
  return s.r->n;
}
