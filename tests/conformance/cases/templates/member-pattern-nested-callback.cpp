/* cf-test
purpose = "Introduce a tag in a nested alias template for a callback."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> using P = void (*)(struct S *, U *);
};
S *q;
int main() { return q ? 0 : 42; }
