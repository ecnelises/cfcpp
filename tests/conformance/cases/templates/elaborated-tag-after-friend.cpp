/* cf-test
purpose = "An elaborated use can follow a friend declaration of the same class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  friend class S;
  struct S *p;
};
S *q;
int main() {
  X<int> a{q};
  return a.p ? 1 : 42;
}
