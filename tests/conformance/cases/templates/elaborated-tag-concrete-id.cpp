/* cf-test
purpose = "Form a pointer to a concrete class template specialization."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n;
};
struct A {
  struct X<int> *p;
};
int main() {
  X<int> s{42};
  A a{&s};
  return a.p->n;
}
