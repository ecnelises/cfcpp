/* cf-test
purpose = "Apply postfix increment to the temporary before selecting its member."
clauses = ["expr.cast", "expr.post.incr"]
mode = "run"
result = 42
*/
struct F {
  int x = 42;
  F &operator++(int) { return *this; }
};
int main() { return (F())++.x; }
