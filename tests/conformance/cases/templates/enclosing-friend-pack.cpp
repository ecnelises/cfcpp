/* cf-test
purpose = "Bind a variadic sibling template in a dependent enclosing class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class X> struct Outer {
  template<class... T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class... U> friend class It;
  };
  template<class... T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer<int>::It<int> i;
  return i.run();
}
