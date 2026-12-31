/* cf-test
purpose = "Match a friend redeclaration that uses the struct class-key."
clauses = ["temp.friend", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct Outer {
  template<class U> struct It;
  template<class T> class Handle {
    int x = 42;
    template<class V> friend struct It;
  };
  template<class U> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
