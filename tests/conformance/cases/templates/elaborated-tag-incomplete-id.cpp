/* cf-test
purpose = "Name a specialization before defining its primary."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A;
struct A<int> *p;
template<class T> struct A {
  T i;
};
int main() {
  A<int> x{42};
  p = &x;
  return p->i;
}
