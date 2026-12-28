/* cf-test
purpose = "Type queries retain array bounds and function signatures, remove top-level cv, and distinguish pointers to qualified elements."
clauses = ["expr.typeid", "basic.type.qualifier", "dcl.array", "type.info"]
mode = "run"
result = 42
*/
#include <typeinfo>
using Row = int[4];
using Unknown = int[];
using F = int(long, char);
using G = int(long, char) noexcept;
int identity(long, char) { return 0; }
#if __cplusplus >= 202302L
static_assert(typeid(const Row) == typeid(Row));
static_assert(typeid(F) != typeid(G));
#endif
int main() {
  const Row data{};
  if (typeid(data) != typeid(Row) || typeid(const Row &) != typeid(Row)) return 1;
  if (typeid(Row) == typeid(int *) || typeid(Row) == typeid(Unknown)) return 2;
  if (typeid(Row *) == typeid(const Row *) || typeid(Row *) == typeid(Unknown *)) return 3;
  if (typeid(identity) != typeid(F) || typeid(F) == typeid(F *)) return 4;
  if (typeid(G) == typeid(F) || typeid(G *) == typeid(F *)) return 5;
  return 42;
}
