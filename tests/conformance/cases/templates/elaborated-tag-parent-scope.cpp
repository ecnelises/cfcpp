/* cf-test
purpose = "A tag already visible from an outer namespace is reused."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
namespace N {
struct A {
  struct S *p;
};
} // namespace N
int main() {
  S s{42};
  N::A a{&s};
  return a.p->n;
}
