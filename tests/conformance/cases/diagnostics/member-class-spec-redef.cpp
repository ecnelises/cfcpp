/* cf-test
purpose = "Reject redefining an explicit specialization of a nested member class template."
clauses = ["temp.expl.spec", "basic.def.odr"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
template <> template <> struct Outer<int>::Inner<long> {
  static constexpr int value = 2;
};
template <> template <> struct Outer<int>::Inner<long> { // cf-fail
  static constexpr int value = 42;
};
