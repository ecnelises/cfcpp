/* cf-test
purpose = "Access the original public member through its own class."
clauses = ["class.access.spec"]
mode = "run"
result = 42
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;
};
int main() { return B::f(41); }
