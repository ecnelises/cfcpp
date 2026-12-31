/* cf-test
purpose = "Diagnose a mismatched friend template after instantiating its enclosing class."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class X> struct Outer {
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
  Outer<int>::It<int> i;
  return i.run();
}
