/* cf-test
purpose = "Expand a nested namespace alias in a pack constraint"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long {
namespace V {
template <class T>
concept Tiny = sizeof(T) == 1;
}
namespace Alias = V;
} // namespace Long
namespace N = Long;
template <N::Alias::Tiny... Ts> int get(Ts...) { return 42; }
int get(...) { return 0; }
int main() { return get('a', 'b') - get(3, 42); }
