/* cf-test
purpose = "An existing global template and a later member template remain distinct friend candidates."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class> class It;
struct Outer {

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
  Outer::It<int> i;
  return i.run();
}
