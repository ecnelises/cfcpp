/* cf-test
purpose = "Find the first matching enclosing member template through an intermediate class."
clauses = ["temp.friend", "class.nest"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T> class It;
  struct Mid {
    template<class T> class Handle {
      int x = 42;
      template<class U> friend class It;
    };
  };
  template<class T> class It {
    Mid::Handle<T> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
