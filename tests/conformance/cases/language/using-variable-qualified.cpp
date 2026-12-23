/* cf-test
purpose = "Nested namespace imports may be used in a deferred class body."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace src {
inline constexpr int size = 14;
}
namespace table {
using src::size;
}
namespace api {
using table::size;
template <int N> struct Read {
  constexpr int get() { return N * size; }
};
} // namespace api
int main() { return api::Read<3>{}.get(); }
