/* cf-test
purpose = "Distinguish public and protected access in a member access requirement."
clauses = ["namespace.udecl", "expr.prim.req"]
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
concept readable = requires(T &t) { t.x; };
struct D : Base {
  using Base::x;
};
int main() { return !readable<Base> && readable<D> ? 42 : 0; }
