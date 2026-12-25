/* cf-test
purpose = "Permit a user-defined conversion on a fixed parameter before substituting the result type"
clauses = ["temp.deduct", "over.ics.user"]
mode = "run"
result = 42
*/
struct X {
  int value;
  X(int n) : value(n) {}
};
template<class T> T pick(X x, T y) { return x.value + y; }
int pick(...) { return 1; }
int main() { return pick(40, 2); }
