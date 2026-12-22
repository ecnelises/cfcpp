/* cf-test
purpose = "Distinct free functions remain distinct call targets after template substitution"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
constexpr int add(int n) { return n + 1; }
constexpr int sub(int n) { return n - 1; }
template <auto f> struct Call {
  static constexpr int run(int n) { return f(n); }
};
static_assert(Call<add>::run(41) == 42);
int main() { return Call<&add>::run(Call<sub>::run(42)); }
