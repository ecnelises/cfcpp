/* cf-test
purpose = "Reject a pointer type for a value parameter pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... V> int pick() { return 19; }
int main() {
  return pick<int *>(); // cf-fail
}
