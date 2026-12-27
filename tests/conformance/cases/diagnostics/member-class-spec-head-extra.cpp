/* cf-test
purpose = "Specializing a member class template of an already specialized enclosing class forbids an extra template<> head."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.template.specialization"
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
template <> struct Outer<int> {
  template <class U> struct Inner {
    static constexpr int value = 2;
  };
};
template <> template <> struct Outer<int>::Inner<long> { // cf-fail
  static constexpr int value = 42;
};
