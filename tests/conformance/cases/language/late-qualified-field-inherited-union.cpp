/* cf-test
purpose = "Apply the derived access to a late anonymous union member only through its using-declaration."
clauses = ["temp.dep", "class.union.anon"]
mode = "run"
result = 42
*/
struct Base {
protected:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
template<class T>
concept readable = requires { T::x; };
struct D : Base {
  using Base::x;
};
int main() { return !readable<Base> && readable<D> ? 42 : 0; }
