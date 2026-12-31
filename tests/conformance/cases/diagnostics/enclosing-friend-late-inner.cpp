/* cf-test
purpose = "A non-template nested class cannot grant access to a later class member by unqualified name."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct Outer {

  class Handle {
    int x = 42;
    template<class U> friend class It;
  };
  template<class T> class It {
    Handle h;

  public:
    int run() { return h.x; } // cf-fail
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
