/* cf-test
purpose = "Bind a nonthrowing specialization through a potentially throwing reference."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f() noexcept { return 42; }
int main() {
  int (&r)() = f;
  return r();
}
