/* cf-test
purpose = "Use the out-of-line member template definition point in an enclosing class template."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct Outer {

  template<class V> class Handle;
  template<class U> class It {
  public:
    int run() {
      Handle<U> h;
      return h.x;
    }
  };
};
template<class T> template<class V> class Outer<T>::Handle {
  int x = 42;
  template<class U> friend class It;
};
int main() {
  Outer<int>::It<int> i;
  return i.run();
}
