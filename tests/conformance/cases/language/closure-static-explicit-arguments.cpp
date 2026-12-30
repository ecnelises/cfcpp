/* cf-test
purpose = "Select a static member template using explicit template arguments."
clauses = ["expr.prim.lambda.capture", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct C {
  template<class T> static constexpr int answer() { return 42; }
  int f() {
    return [this] {
      if constexpr (answer<int>() == 42)
        return 42;
      return 0;
    }();
  }
};
int main() { return C{}.f(); }
