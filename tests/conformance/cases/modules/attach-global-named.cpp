/* cf-test
purpose = "Complete a global class template in a repeated namespace after import."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_named.cppm"]
mode = "run"
result = 42
*/
import attach_global_named;
namespace n {
template<class U> struct X {
  U x;
};
} // namespace n
int main() { return n::X<int>{42}.x; }
