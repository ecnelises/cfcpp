/* cf-test
purpose = "Match renamed parameters whose constant parameter type depends on the first parameter."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class X> struct Outer {
  template<class T, T I> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U, U N> friend class It;
  };
  template<class T, T I> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer<int>::It<int, 4> i;
  return i.run();
}
