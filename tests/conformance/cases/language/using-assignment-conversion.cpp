/* cf-test
purpose = "Accept an implicit conversion yielding a base temporary."
clauses = ["over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
struct Wrapper {
  operator Base() const { return {20}; }
};
int main() {
  D obj{{0}, 22};
  obj = Wrapper{};
  return obj.n + obj.extra;
}
