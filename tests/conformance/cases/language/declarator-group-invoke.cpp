/* cf-test
purpose = "Call the temporary when the following empty parentheses cannot start a cast operand."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct F {
  int operator()() const { return 42; }
};
int main() { return (F())(); }
