/* cf-test
purpose = "Allow a friend constructor to destroy an initialized private-destructor member."
clauses = ["class.access","except.ctor"]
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
template <class T> struct A {
  A(int) {}

private:
  ~A() { total = 42; }
  friend struct Y;
};
struct Y {
  A<int> a;
  Y() : a(0) { throw 42; }
};
int main() {
  try {
    auto p = new Y;
  } catch (int) {
    return total;
  }
  return 0;
}
