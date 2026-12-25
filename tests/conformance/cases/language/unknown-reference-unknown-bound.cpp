/* cf-test
purpose = "Permit passing and self-comparing element 0 of an unknown-bound array reference in C++23/26 constant evaluation."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
extern int (&ext_arr)[];
constexpr bool same_first(int (&a)[]) { return &a[0] == a; }
static_assert(same_first(ext_arr));
int check(int (&a)[]) {
  static_assert(same_first(a));
  return 42;
}
int backing[2] = {1, 2};
int (&ext_arr)[] = backing;
int main() { return check(backing); }
