/* cf-test
purpose = "Reject later members introduced by deferred parsing of the enclosing class template."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class X> struct Outer {

  template<class T> class Handle {
    int x = 42;
    template<class U> friend class It;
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
