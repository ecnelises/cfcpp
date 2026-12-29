/* cf-test
purpose = "An earlier nested class is visible in a deeper class."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S {
    int n;
  };
  struct B {
    struct S *p;
  };
};
int main() {
  A<int>::S s{42};
  A<int>::B b{&s};
  return b.p->n;
}
