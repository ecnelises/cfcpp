/* cf-test
purpose = "An unrelated friend declaration in a class template gives a sibling no access."
clauses = ["temp.friend", "class.access.nest"]
mode = "diagnose"
code = "E.member.access"
*/
template<class X> struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class> friend class Other;
  };
  template<class T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; } // cf-fail
  };
};
int main() {
  Outer<int>::It<int> i;
  return i.run();
}
