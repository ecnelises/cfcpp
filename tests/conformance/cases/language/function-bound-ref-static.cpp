/* cf-test
purpose = "Call a static member specialization by reference."
clauses = ["over.over"]
mode = "run"
result = 42
*/
struct S {
  template<class T> static T f() { return 42; }
};
int main() {
  int (&r)() = S::f;
  return r();
}
