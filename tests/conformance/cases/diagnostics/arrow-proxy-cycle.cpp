/* cf-test
purpose = "Repeated selection of the same arrow overload cannot yield a pointer"
clauses = ["over.ref"]
mode = "diagnose"
code = "E.operator.arrow.cycle"
*/
struct P {
  int n;
  P &operator->() { return *this; }
};
int main() {
  P p{};
  return p->n; // cf-fail
}
