/* cf-test
purpose = "A member introduced between the forward declaration and the class definition is visible to the friend."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
struct Outer {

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
