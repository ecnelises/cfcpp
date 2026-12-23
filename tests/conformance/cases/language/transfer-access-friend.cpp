/* cf-test
purpose = "A friend class implicitly copies a private member of its field type."
clauses = ["class.copy.ctor","class.friend"]
mode = "run"
result = 42
*/
struct F;
struct Member {
  int n = 40;
  Member() = default;

private:
  friend struct F;
  Member(const Member &m) : n(m.n + 2) {}
};
struct F {
  Member m;
};
int main() {
  F a;
  F b = a;
  return b.m.n;
}
