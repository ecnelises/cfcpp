/* cf-test
purpose = "Instantiate cleanup of a dependent member when its owner construction throws."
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
  X<T> x;
  Y() : x(42) { throw 1; }
};
int main() {
  try {
    auto p = new Y<int>;
  } catch (int) {
    return total;
  }
  return 1;
}
