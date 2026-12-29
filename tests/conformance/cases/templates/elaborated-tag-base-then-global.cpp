/* cf-test
purpose = "A later global definition cannot displace an inherited binding."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  struct S {
    int n;
  };
};
template<class T> struct A : B {
  struct S *p;
};
struct S {};
int main() {
  B::S s{42};
  A<int> a{};
  a.p = &s;
  return a.p->n;
}
