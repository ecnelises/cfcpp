/* cf-test
purpose = "A dependent explicit specifier evaluating to false permits copy initialization."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Holder {
  int n;
  Holder(int v) : n(v) {}
};
template <class T> explicit(sizeof(T) == 1) Holder(T) -> Holder<T>;
int main() {
  Holder h = 42;
  Holder<int> &ref = h;
  return ref.n;
}
