/* cf-test
purpose = "Compare a grouped integer value-initialization with zero."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return (int()) == 0 ? 42 : 1; }
