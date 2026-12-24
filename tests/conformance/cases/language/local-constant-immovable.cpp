/* cf-test
purpose = "Initialize an immovable local from a constant factory and destroy it once"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
int n;
struct X {
  int x;
  X(X &&) = delete;
  X(const X &) = delete;
  constexpr X(int v) : x(v) {}
  constexpr ~X() {
    if !consteval {
      n += x;
    }
  }
};
constexpr X f() {
  if consteval {
    return X(21);
  } else {
    return X(2);
  }
}
int get() {
  constexpr X x = f();
  return x.x;
}
int main() {
  int x = get();
  return x + n;
}
