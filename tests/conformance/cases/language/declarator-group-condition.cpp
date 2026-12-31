/* cf-test
purpose = "Use the conversion as the condition of a conditional expression."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return (bool()) ? 0 : 42; }
