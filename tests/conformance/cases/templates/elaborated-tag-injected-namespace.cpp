/* cf-test
purpose = "Complete a tag inside the namespace containing the template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  struct S *p;
};
struct S {
  int n;
};
} // namespace N
int main() {
  N::S s{42};
  N::X<void> x{&s};
  return x.p->n;
}
