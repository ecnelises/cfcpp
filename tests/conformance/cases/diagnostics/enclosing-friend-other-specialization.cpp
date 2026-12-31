/* cf-test
purpose = "Deny access from a different specialization of the same primary template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    friend class It<long>;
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
