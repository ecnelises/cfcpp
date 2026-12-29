/* cf-test
purpose = "A throwing specialization cannot bind to a nonthrowing function reference."
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
template<class T> T f() {
  return 42;
}
int main() {
  int (&r)() noexcept = f; // cf-fail
  return r();
}
