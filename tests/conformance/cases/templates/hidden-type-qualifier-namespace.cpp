/* cf-test
purpose = "An intervening namespace object does not hide the qualifier."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct M {
  using U = int;
};
namespace X {
int M;
M::U y = 42;
} // namespace X
int main() { return X::y; }
