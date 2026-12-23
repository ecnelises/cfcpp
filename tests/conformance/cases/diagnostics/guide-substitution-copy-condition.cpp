/* cf-test
purpose = "Evaluate the explicit condition after substituting the guide's parameters."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class I> explicit(sizeof(I) > 1) Holder(I) -> Holder<I>;
int main() {
  Holder h = 42; // cf-fail
  return h.n;
}
