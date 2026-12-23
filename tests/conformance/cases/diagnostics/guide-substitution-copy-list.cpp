/* cf-test
purpose = "Reject the explicit guide selected by copy-list initialization."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.init.explicit"
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class I> explicit Holder(I) -> Holder<I>;
int main() {
  Holder h = {42}; // cf-fail
  return h.n;
}
