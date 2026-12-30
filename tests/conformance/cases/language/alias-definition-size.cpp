/* cf-test
purpose = "Leave an otherwise empty class empty after a union alias."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct C {
  using A = union {
    int x;
    long y;
  };
};
int main() { return sizeof(C) == 1 ? 42 : 0; }
