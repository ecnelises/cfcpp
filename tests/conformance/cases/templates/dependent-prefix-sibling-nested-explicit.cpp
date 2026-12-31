/* cf-test
purpose = "A nested class template can name a sibling specialization explicitly."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct O {
  struct Mid {
    template<class> struct Foo {
      int x = 42;
    };
  };
  template<class> struct Other {
    int run() {
      typename Mid::template Foo<int> h;
      return h.x;
    }
  };
};
int main() { return O<int>::Other<int>{}.run(); }
