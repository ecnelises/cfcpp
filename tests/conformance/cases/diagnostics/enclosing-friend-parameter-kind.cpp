/* cf-test
purpose = "Reject a friend redeclaration with a constant parameter in place of a type."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<int V> friend class It; // cf-fail
  };
  template<class T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
