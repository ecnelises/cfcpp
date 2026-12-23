/* cf-test
purpose = "A false explicit specifier permits copy-list initialization."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
explicit(false) Holder(int) -> Holder<long>;
int main() {
  Holder h = {42};
  Holder<long> &ref = h;
  return ref.n;
}
