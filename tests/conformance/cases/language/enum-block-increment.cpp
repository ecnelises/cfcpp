/* cf-test
purpose = "Advance enumerators with a fixed byte-sized base."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum : unsigned char {
    first = 40,
    second,
    answer,
  };
  return answer;
}
