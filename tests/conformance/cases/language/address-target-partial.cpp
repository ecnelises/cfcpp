/* cf-test
purpose = "Combine an explicit leading type with a result deduced from the target."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class A, class B> B f(A n) { return B(n) + 1; }
int main() {
  int (*p)(long) = f<long>;
  return p(41);
}
