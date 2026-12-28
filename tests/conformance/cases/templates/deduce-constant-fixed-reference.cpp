/* cf-test
purpose = "Compare a fixed reference pattern against its referent during partial specialization."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
int a = 1, b = 1;
template<class, int &N> struct X {
  static constexpr int v = 2;
};
template<class T> struct X<T, a> {
  static constexpr int v = 40;
};
int main() { return X<int, a>::v + X<int, b>::v; }
