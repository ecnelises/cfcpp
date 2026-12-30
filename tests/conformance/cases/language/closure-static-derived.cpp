/* cf-test
purpose = "Find an inherited static member through a captured derived object."
clauses = ["class.static.mfct", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int answer() { return 42; }
  int x = 1;
};
struct C : B {
  int f() {
    return [this] {
      if constexpr (answer() == 42)
        return x + 41;
      return 0;
    }();
  }
};
int main() { return C{}.f(); }
