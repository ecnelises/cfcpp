/* cf-test
purpose = "A member template shadows a same-named namespace template for access to a nested class."
clauses = ["class.friend", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class> struct Read;
struct Q {
  template<class> struct Read;
  template<class T> class S {
    int x = 42;
    template<class> friend struct Read;
  };
};
template<class> struct Read {
  static int get(Q::S<int> s) { return s.x; } // cf-fail
};
int main() { return Read<int>::get({}); }
