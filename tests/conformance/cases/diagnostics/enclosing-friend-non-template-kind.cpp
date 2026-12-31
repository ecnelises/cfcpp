/* cf-test
purpose = "Check the parameter list when a non-template nested class befriends a template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct Outer {
  template<class T> class It;
  class Handle {
    int x = 42;
    template<int V> friend class It; // cf-fail
  };
  template<class T> class It {
    Handle h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
