/* cf-test
purpose = "A forward-declared sibling may be befriended by an out-of-line member template definition."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
struct Outer {
  template<class> class It;
  template<class V> class Handle;
  template<class U> class It {
  public:
    int run() {
      Handle<U> h;
      return h.x;
    }
  };
};
template<class V> class Outer::Handle {
  int x = 42;
  template<class U> friend class It;
};
int main() {
  Outer::It<int> i;
  return i.run();
}
