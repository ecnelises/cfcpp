/* cf-test
purpose = "Introduce the type of a reference parameter in a function pointer alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  using P = void (*)(struct S &, T);
};
struct S {
  int n;
};
void run(S &s, int v) { s.n = v; }
int main() {
  X<int>::P p = run;
  S s{};
  p(s, 42);
  return s.n;
}
