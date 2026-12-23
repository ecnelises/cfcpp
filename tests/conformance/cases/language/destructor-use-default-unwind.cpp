/* cf-test
purpose = "Unwind a member initialized before an implicit constructor fails."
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
struct Bad {
  Bad() { throw 1; }
};
struct Y {
  X<int> x{42};
  Bad b;
};
int main() {
  try {
    auto p = new Y;
  } catch (int) {
    return total;
  }
  return 1;
}
