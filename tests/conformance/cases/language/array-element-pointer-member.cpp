/* cf-test
purpose = "Lay out a pointer to an array before completing the element."
clauses = ["dcl.array", "class.mem"]
mode = "run"
result = 42
*/
struct S;
struct C {
  S (*data)[2];
};
int main() { return 42; }
