/* cf-test
purpose = "A defaulted nonmember friend comparison also declares the corresponding equality operator."
clauses = ["class.spaceship","class.compare.default"]
mode = "run"
result = 42
*/
#include <compare>
struct Key {
  int n;
  friend auto operator<=>(const Key&,const Key&) = default;
};
int main() { return Key{41}<Key{42} && Key{1}==Key{1} ? 42 : 1; }
