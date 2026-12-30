/* cf-test
purpose = "Initialize the destination directly through a conditionally explicit constructor in constant evaluation."
clauses = ["over.match.list", "class.conv.ctor", "over.match.ctor"]
mode = "run"
result = 42
*/
struct Count {
  int n;
  constexpr Count(int v) : n(v) {}
};
template<bool direct> struct Amount {
  int n;
  constexpr explicit(direct) Amount(Count source) : n(source.n) {}
};
constexpr Amount<true> value({42});
static_assert(value.n == 42);
int main() { return value.n; }
