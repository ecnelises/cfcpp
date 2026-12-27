/* cf-test
purpose = "Reject an explicit specialization of a nested member class template in an unrelated namespace."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.template.scope"
*/
namespace A {
template <class T> struct Outer {
  template <class U> struct Inner {
    static constexpr int value = 1;
  };
};
} // namespace A
namespace B {
template <> template <> struct A::Outer<int>::Inner<long> { // cf-fail
  static constexpr int value = 42;
};
} // namespace B
