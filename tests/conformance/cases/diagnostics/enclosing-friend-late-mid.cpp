/* cf-test
purpose = "Preserve the class definition point across an additional nesting level."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct Outer {

  struct Mid {
    template<class T> class Handle {
      int x = 42;
      template<class U> friend class It;
    };
  };
  template<class T> class It {
    Mid::Handle<int> h;

  public:
    int run() { return h.x; } // cf-fail
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
