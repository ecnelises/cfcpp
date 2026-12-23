/* cf-test
purpose = "Clean up a designated initializer prefix when a later member fails."
clauses = ["dcl.init.aggr","except.ctor"]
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
  X<int> x;
  Bad b;
};
int main() {
  try {
    auto p = new Y{.x = 42, .b = {}};
  } catch (int) {
    return total;
  }
  return 1;
}
