/* cf-test
purpose = "Forbid a template declaration with a friend type pack expansion."
clauses = ["class.friend", "temp.pre"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
template <class... T> struct A {
  struct Nested;
};
struct X {
  template <class... U> friend class A<U>::Nested...; // cf-fail
};
