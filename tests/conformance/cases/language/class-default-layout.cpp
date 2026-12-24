/* cf-test
purpose = "Use final class layout in an earlier default argument."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Record {
  static constexpr int bytes(int n = sizeof(Record)) { return n; }
  int words[10];
  short extra;
};
static_assert(Record::bytes() == sizeof(Record));
int main() { return Record::bytes() - sizeof(Record) + 42; }
