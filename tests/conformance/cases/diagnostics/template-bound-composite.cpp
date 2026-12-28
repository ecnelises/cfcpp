/* cf-test
purpose = "Reject a mismatched enclosing type within a partially dependent structural type."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <class T, class U> struct Pair {
  T a;
  U b;
};
template <class T, template <class X, Pair<T, X>> class F> struct Apply {};
template <class X, Pair<int, X>> struct M {};
Apply<long, M> invalid; // cf-fail
