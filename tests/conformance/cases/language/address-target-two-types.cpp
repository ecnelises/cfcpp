/* cf-test
purpose = "Deduce different template parameters from the input and result types."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class R, class A> R convert(A a) { return static_cast<R>(a + 2); }
int main() {
  int (*p)(double) = convert;
  return p(40.0);
}
