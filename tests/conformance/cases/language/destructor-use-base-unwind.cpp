/* cf-test
purpose = "Destroy a dependent base after its derived constructor throws."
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
template <class T> struct Y : X<T> {
  Y() : X<T>(42) { throw 0; }
};
int main() {
  try {
    auto p = new Y<int>;
  } catch (int) {
    return total;
  }
  return 0;
}
