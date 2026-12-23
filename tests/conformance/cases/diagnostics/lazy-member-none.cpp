/* cf-test
purpose = "Reject an unsatisfied member after the derived type is complete"
clauses = ["over.match.viable","temp.inst"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class D> struct B {
  int f()
    requires requires(D d) { d.n; }
  {
    return 42;
  }
};
struct W : B<W> {};
int main() {
  W w;
  return w.f(); // cf-fail
}
