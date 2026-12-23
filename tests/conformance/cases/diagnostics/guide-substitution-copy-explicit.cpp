/* cf-test
purpose = "Exclude a user-defined explicit guide during copy initialization."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class I> explicit Holder(I) -> Holder<I>;
int main() {
  Holder h = 42; // cf-fail
  return h.n;
}
