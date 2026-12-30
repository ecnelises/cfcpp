/* cf-test
purpose = "Let a block-scope callable hide the member overload set."
clauses = ["expr.prim.lambda.capture", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int answer(int i) { return i; }
  static int answer(float) = delete;
};
struct C : B {
  using B::answer;
  int x = 2;
  int answer() const { return x; }
  int run() {
    return [this] {
      auto answer = [](int i) { return i; };
      static_assert(answer(42) == 42);
      return answer(42);
    }();
  }
};
int main() { return C{}.run(); }
