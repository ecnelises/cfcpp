/* cf-test
purpose = "Keep high bits when combining earlier enumerators in a wide enumeration."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum Bits : unsigned long long { Hi = 1ull << 39, Top = 1ull << 45 };
enum Set : unsigned long long {
  A = N::Hi | 2,
  B = N::Top | N::A,
  C = (N::B >> 45) == 1 ? 42 : 0
};
} // namespace N
int main() { return N::C; }
