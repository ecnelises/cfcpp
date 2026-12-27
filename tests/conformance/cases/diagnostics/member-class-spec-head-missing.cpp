/* cf-test
purpose = "Specializing a nested member class template of an implicitly instantiated class requires both template<> heads."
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
template <> struct Outer<int>::Inner<long> { // cf-fail
  static constexpr int value = 42;
};
