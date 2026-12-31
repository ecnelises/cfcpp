/* cf-test
purpose = "An earlier sibling declaration alone does not grant private access."
clauses = ["temp.friend", "class.access.nest"]
mode = "diagnose"
code = "E.member.access"
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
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
