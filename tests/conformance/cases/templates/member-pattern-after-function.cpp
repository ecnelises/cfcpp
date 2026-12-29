/* cf-test
purpose = "Track a new class declaration following a member function body."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S *f() {
    struct R *p;
    return nullptr;
  }
  struct V *v;
};
V *p;
int main() {
  X<int> a{p};
  return a.v ? 1 : 42;
}
