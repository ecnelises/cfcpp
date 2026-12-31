/* cf-test
purpose = "Retain namespace qualification on a concrete class."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
namespace ns {
struct C {
  int v;
};
} // namespace ns
template<class M> int choose(M ns::C::*) { return 42; }
int main() { return choose(&ns::C::v); }
