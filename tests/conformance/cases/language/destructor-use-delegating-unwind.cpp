/* cf-test
purpose = "Destroy the completed object when its delegating constructor throws."
clauses = ["class.base.init","except.ctor"]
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
template <class T> struct Y {
  Y(int) {}
  Y() : Y(1) { throw 5; }
  ~Y() { total = 42; }
};
int main() {
  try {
    auto p = new Y<int>;
  } catch (int) {
    return total;
  }
  return 0;
}
