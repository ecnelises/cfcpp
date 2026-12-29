/* cf-test
purpose = "Instantiate a member pointer referring to a namespace union."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  union S *p;
};
union S {
  int i;
};
int main() {
  S s{42};
  X<void> x{&s};
  return x.p->i;
}
