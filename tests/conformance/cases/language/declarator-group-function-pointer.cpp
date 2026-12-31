/* cf-test
purpose = "Retain a valid pointer-to-function cast."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int id(int q) { return q; }
int main() { return ((int (*)(int))(&id))(42); }
