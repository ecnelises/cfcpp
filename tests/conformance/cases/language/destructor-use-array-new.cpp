/* cf-test
purpose = "Destroy array elements completed before a failed element constructor."
clauses = ["expr.new","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
struct R {
  int n;
  R(int v) : n(v) {
    if (v == 0)
      throw 0;
  }
};
template <class T> struct M {
  X<T> x;
  R r;
  M(int a) : x(a), r(a) {}
};
int main() {
  try {
    auto p = new M<int>[3]{20, 22, 0};
  } catch (int) {
    return total;
  }
  return 1;
}
