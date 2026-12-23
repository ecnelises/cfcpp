/* cf-test
purpose = "Destroy completed aggregate elements after a later initializer throws."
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
    auto p = new Y{42, {}};
  } catch (int) {
    return total;
  }
  return 1;
}
