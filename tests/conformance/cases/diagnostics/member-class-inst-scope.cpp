/* cf-test
purpose = "Reject an explicit instantiation of a nested member class template in an unrelated namespace."
clauses = ["temp.explicit", "temp.mem"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.template.scope"
*/
namespace A {
template <class T> struct Outer {
  template <class U> struct Inner {
    int f() { return 42; }
  };
};
} // namespace A
namespace B {
template struct A::Outer<int>::Inner<long>; // cf-fail
} // namespace B
