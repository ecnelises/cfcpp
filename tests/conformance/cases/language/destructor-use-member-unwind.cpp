/* cf-test
purpose = "Destroy a complete member after a scalar new constructor throws."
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
struct Y {
  X<int> x;
  Y() : x(42) { throw 1; }
};
int main() {
  try {
    auto p = new Y;
  } catch (int) {
    return total;
  }
  return 1;
}
