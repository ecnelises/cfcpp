/* cf-test
purpose = "Substitute an argument inside the elaborated type of a field."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n;
};
template<class T> struct A {
  struct X<T> *p;
};
int main() {
  X<int> s{42};
  A<int> a{&s};
  return a.p->n;
}
