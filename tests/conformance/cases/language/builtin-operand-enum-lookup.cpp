/* cf-test
purpose = "Do not restart operator lookup after a conversion to an enum."
clauses = ["over.built", "over.match.oper"]
mode = "run"
result = 42
*/
namespace N {
enum E { v = 42 };
int operator+(E) { return 0; }
} // namespace N
struct C {
  operator N::E() const { return N::v; }
};
int main() { return +C{}; }
