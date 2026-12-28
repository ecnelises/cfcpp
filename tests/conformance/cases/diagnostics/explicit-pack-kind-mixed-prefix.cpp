/* cf-test
purpose = "Check the kind of each argument after the ordinary prefix."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class X, class... T> int pick(X) { return 40 + sizeof...(T); }
template<class X, int... N> int pick(X) { return (N + ... + 0); }
int main() {
  return pick<int, short, 1>(0); // cf-fail
}
