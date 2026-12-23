/* cf-test
purpose = "Adjust a forwarding reference to an lvalue-reference function target."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> int apply(T &&t) { return t + 1; }
int main() {
  int (*p)(int &) = apply;
  int i = 41;
  return p(i);
}
