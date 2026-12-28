/* cf-test
purpose = "Reject an explicit array type when the only candidate expects integers."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... V> int pick() { return 19; }
int main() {
  return pick<int[2]>(); // cf-fail
}
