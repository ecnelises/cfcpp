/* cf-test
purpose = "Unwind both elements of an array member when a later member throws."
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
  X<int> x[2]{20, 22};
  Bad b;
  Y() {}
};
int main() {
  try {
    auto p = new Y;
  } catch (int) {
    return total;
  }
  return 1;
}
