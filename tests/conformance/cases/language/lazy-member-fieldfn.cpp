/* cf-test
purpose = "A matching member function hides an outer callable object"
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Call {
  int operator()() const { return 2; }
};
inline constexpr Call value{};
struct X {
  int value() const { return 42; }
  int result() const { return value(); }
};
int main() {
  X x;
  return x.result();
}
