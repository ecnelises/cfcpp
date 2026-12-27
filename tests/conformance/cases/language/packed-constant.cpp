/* cf-test
purpose = "Constant addresses of packed subobjects in different array elements survive evaluation."
clauses = ["expr.const", "expr.sub", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Entry { char tag; int n; };
#pragma pack(pop)
struct Table { Entry values[2]; };
constexpr Table table{{{1, 14}, {2, 28}}};
constexpr auto first = &table.values[0].n;
constexpr auto last = &table.values[1].n;
static_assert(*first + *last == 42);
int main() { return *first + *last; }
