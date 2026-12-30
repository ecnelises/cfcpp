/* cf-test
purpose = "Name a public static member of a private base from the immediate derived class."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {
public:
  static int g() { return f(41); }
};
int main() { return Top::g(); }
