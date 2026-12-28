/* cf-test
purpose = "Reject a type argument for the only constant pack candidate."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... V> int pick() { return 19; }
int main() {
  return pick<int>(); // cf-fail
}
