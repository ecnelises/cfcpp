/* cf-test
purpose = "Implicit assignment can use a member type's friendship grant."
clauses = ["class.copy.assign","class.friend"]
mode = "run"
result = 42
*/
struct F;
struct Member {
  int n = 40;

private:
  friend struct F;
  Member &operator=(const Member &m) {
    n = m.n + 2;
    return *this;
  }
};
struct F {
  Member m;
};
int main() {
  F a, b;
  b = a;
  return b.m.n;
}
