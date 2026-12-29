/* cf-test
purpose = "Apply the class template default to an empty argument list."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T = int> struct X {
  T n;
};
struct X<> *p;
int main() {
  X<int> x{42};
  p = &x;
  return p->n;
}
