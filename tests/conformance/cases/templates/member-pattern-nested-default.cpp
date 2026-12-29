/* cf-test
purpose = "Introduce a tag in a nested template default argument."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U = struct S> struct B {};
};
S *q;
int main() { return q ? 0 : 42; }
