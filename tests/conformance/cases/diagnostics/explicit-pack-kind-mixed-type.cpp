/* cf-test
purpose = "Reject a constant after a type in a homogeneous argument pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() {
  return pick<int, 42>(); // cf-fail
}
