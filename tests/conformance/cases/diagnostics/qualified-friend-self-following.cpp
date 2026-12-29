/* cf-test
purpose = "Friendship does not change lookup of the qualified primary in a following alias."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
template<class T> class X {
  template<class> friend class ::X;
  using Bad = ::X; // cf-fail
};
int main() { return 42; }
