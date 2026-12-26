/* cf-test
purpose = "Retain the actual array bound after conversion through a pointer to an array of unknown bound."
clauses = ["expr.static.cast", "expr.const.core", "conv.qual"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int rows[][2]{{1, 2}, {3, 4}, {5, 6}};
constexpr const int (*row)[] = rows;
constexpr const void *p = row;
constexpr auto wrong = static_cast<const int (*)[6]>(p); // cf-fail
