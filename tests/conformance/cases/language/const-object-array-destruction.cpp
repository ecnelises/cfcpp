/* cf-test
purpose = "Restore access to state for all destructors of a const array."
clauses = ["class.dtor","dcl.type.cv"]
mode = "run"
result = 42
*/
int sum;
struct C {
  int value;
  ~C() {
    value += 1;
    sum += value;
  }
};
int main() {
  {
    const C a[]{{19}, {21}};
  }
  return sum;
}
