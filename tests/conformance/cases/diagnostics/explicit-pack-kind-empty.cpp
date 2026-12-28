/* cf-test
purpose = "Both candidates remain viable when neither pack has an element."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() {
  return pick<>(); // cf-fail
}
