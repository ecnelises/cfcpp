/* cf-test
purpose = "Reach one static member along two paths to the same base."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int k = 42;
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int main() { return D::B::B::k; }
