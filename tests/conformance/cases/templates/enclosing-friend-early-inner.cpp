/* cf-test
purpose = "A previously declared member template may access a non-template nested class of its enclosing specialization."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
template<class X> struct Outer {
  template<class T> class It;
  class Handle {
    int x = 42;
    template<class U> friend class It;
  };
  template<class T> class It {
  public:
    int run() { return Handle{}.x; }
  };
};
int main() { return Outer<int>::It<int>{}.run(); }
