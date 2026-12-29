/* cf-test
purpose = "Resolve a template-id in another namespace."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  T n;
};
} // namespace N
struct A {
  struct N::X<int> *p;
};
int main() {
  N::X<int> s{42};
  A a{&s};
  return a.p->n;
}
