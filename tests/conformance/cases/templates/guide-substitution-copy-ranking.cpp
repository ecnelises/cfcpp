/* cf-test
purpose = "Exclude explicit guides before copy initialization but rank them in direct initialization."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class T> Holder(T) -> Holder<int>;
explicit Holder(int) -> Holder<long>;
int main() {
  Holder h = 42;
  Holder<int> &ref = h;
  Holder m(42);
  Holder<long> &z = m;
  return ref.n == z.n ? 42 : 0;
}
