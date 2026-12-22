/* cf-test
purpose = "A failed return destroys the result before the remaining locals and can construct its replacement."
clauses = ["except.ctor","stmt.return"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Result {
  int id;
  ~Result() { n = 10 * n + id; }
};
struct Fail {
  ~Fail() noexcept(false) { throw 1; }
};
Result choose() {
  try {
    Result a{1};
    Fail f;
    Result b{3};
    return Result{2};
  } catch (int) {
    return Result{4};
  }
}
int main() {
  {
    Result c = choose();
    if (n != 321 || c.id != 4)
      return 1;
  }
  return n == 3214 ? 42 : 2;
}
