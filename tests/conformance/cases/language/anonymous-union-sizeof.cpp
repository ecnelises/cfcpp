/* cf-test
purpose = "Members of an anonymous union can be named through the enclosing class in an unevaluated operand."
clauses = ["class.union.anon", "expr.sizeof"]
mode = "run"
result = 42
*/
struct Entry { union { short half; int whole; }; };
static_assert(sizeof(Entry::whole) == sizeof(int));
int main() { Entry entry{}; entry.whole = 42; return entry.whole; }
