/* cf-test
purpose = "A qualified global class template friend does not grant access to a same-named class member template."
clauses = ["class.friend", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class> class It;
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U> friend class ::It;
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
