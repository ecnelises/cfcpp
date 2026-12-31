/* cf-test
purpose = "A later sibling does not acquire access when the outer class template is instantiated."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class X> struct Outer {
  class Handle {
    int x = 42;
    template<class U> friend class It;
  };
  template<class T> class It {
  public:
    int run() { return Handle{}.x; } // cf-fail
  };
};
int main() { return Outer<int>::It<int>{}.run(); }
