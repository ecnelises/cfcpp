/* cf-test
purpose = "Form the second template alias while the first type is incomplete."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  using F = void (*)(struct S &);
};
template<class T> struct B {
  using F = void (*)(S &);
};
int main() {
  B<int>::F f = nullptr;
  return f ? 1 : 42;
}
