/* cf-test
purpose = "Use an out-of-line definition of a non-template nested class inside a template."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct Outer {

  class Handle;
  template<class U> class It {
  public:
    int run() {
      Handle h;
      return h.x;
    }
  };
};
template<class T> class Outer<T>::Handle {
  int x = 42;
  template<class U> friend class It;
};
int main() {
  Outer<int>::It<int> i;
  return i.run();
}
