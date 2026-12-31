/* cf-test
purpose = "Instantiation cannot bind a nested class friend to a later sibling declaration."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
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
