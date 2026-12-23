/* cf-test
purpose = "Propagate cleanup through an implicitly destructible member."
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
  Y() : x(42) {}
};
struct Owner {
  Y y;
  Owner() { throw 1; }
};
int main() {
  try {
    auto p = new Owner;
  } catch (int) {
    return total;
  }
  return 1;
}
