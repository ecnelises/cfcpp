/* cf-test
purpose = "A later argument can disqualify the candidate after two matching types."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() {
  return pick<int, short, 42>(); // cf-fail
}
