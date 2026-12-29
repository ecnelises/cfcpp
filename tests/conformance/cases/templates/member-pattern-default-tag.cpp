/* cf-test
purpose = "Introduce a tag in a default type argument."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T, class S = class U> struct A {
  S *p;
};
U *q;
int main() {
  A<void> a{q};
  return a.p ? 0 : 42;
}
