/* cf-test
purpose = "Introduce a class in a pointer typedef."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  typedef struct S *P;
  P p;
};
S *q;
int main() {
  X<char> a{q};
  return a.p ? 1 : 42;
}
