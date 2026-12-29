/* cf-test
purpose = "A dependent base cannot replace a new namespace tag at instantiation."
clauses = ["class.member.lookup", "temp.dep"]
mode = "run"
result = 42
*/
struct B {
  struct S {};
};
template<class T> struct A : T {
  struct S *s;
};
struct S {
  int n;
};
int main() {
  S s{42};
  A<B> a{};
  a.s = &s;
  return a.s->n;
}
