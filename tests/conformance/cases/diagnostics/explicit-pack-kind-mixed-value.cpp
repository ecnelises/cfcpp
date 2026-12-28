/* cf-test
purpose = "Reject a type after a constant in a homogeneous argument pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() {
  return pick<42, int>(); // cf-fail
}
