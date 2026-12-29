/* cf-test
purpose = "Make a new type visible without instantiating the class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct S *p;
};
S *q;
int main() { return q == nullptr ? 42 : 0; }
