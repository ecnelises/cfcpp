/* cf-test
purpose = "Select the overload whose specialized function type matches parameter and result."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T f(double v) { return T(v); }
template <class T> T f(int v) { return T(v + 2); }
int main() {
  int (*p)(int) = f;
  return p(40);
}
