/* cf-test
purpose = "Reject an explicit specialization of a nested member class template after it has been explicitly instantiated."
clauses = ["temp.expl.spec", "temp.explicit"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.template.specialization"
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
template struct Outer<int>::Inner<long>;
template <> template <> struct Outer<int>::Inner<long> { // cf-fail
  static constexpr int value = 42;
};
