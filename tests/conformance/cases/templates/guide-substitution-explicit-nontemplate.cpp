/* cf-test
purpose = "Direct-list initialization considers a non-template explicit guide."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
explicit Holder(int) -> Holder<long>;
int main() {
  Holder h{42};
  Holder<long> &ref = h;
  return ref.n;
}
