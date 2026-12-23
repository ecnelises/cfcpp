/* cf-test
purpose = "Member comparisons with distinct trailing constraints can still be rewritten."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "run"
result = 42
years = [23, 26]
*/
template <int I> struct X {
  bool operator==(int) const
    requires(I > 0)
  {
    return true;
  }
  bool operator!=(int) const
    requires(I > 1)
  {
    return false;
  }
};
int main() { return 1 == X<2>{} ? 42 : 0; }
