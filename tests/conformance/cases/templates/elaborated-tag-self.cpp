/* cf-test
purpose = "An injected class name inside a template does not require arguments."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct X *p;
  int n;
};
int main() {
  X<int> a{nullptr, 42};
  a.p = &a;
  return a.p->n;
}
