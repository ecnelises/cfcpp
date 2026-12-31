/* cf-test
purpose = "Use the point of the partial specialization when its primary was declared before the sibling."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
struct Outer {

  template<class V> class Handle;
  template<class U> class It {
  public:
    int run() {
      Handle<U *> h;
      return h.x;
    }
  };
};
template<class V> class Outer::Handle<V *> {
  int x = 42;
  template<class U> friend class It;
};
int main() {
  Outer::It<int> i;
  return i.run();
}
