/* cf-test
purpose = "Defaulted variable template specializations distinguish the primary and explicit arguments."
clauses = ["temp.param", "temp.expl.spec", "temp.type"]
mode = "run"
result = 42
*/
template <class T, class Tag = char> inline constexpr int rank = 1;
template <> inline constexpr int rank<int> = 40;
template <class U> inline constexpr int rank<U *> = 2;
static_assert(rank<int, short> == 1 && rank<long *, int> == 1);
int main() { return rank<int, char> + rank<long *>; }
