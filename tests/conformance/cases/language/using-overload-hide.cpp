/* cf-test
purpose = "A corresponding derived declaration hides only one imported overload"
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
  int read(int) { return 1; }
  int read(long) { return 40; }
};
struct Child : Base {
  using Base::read;
  int read(int) { return 2; }
};
int main() {
  Child x;
  return x.read(1) + x.read(1L);
}
