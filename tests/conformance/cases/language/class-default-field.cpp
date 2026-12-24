/* cf-test
purpose = "Complete the outer type before checking a default member initializer of an inner type."
clauses = ["class.mem", "class.base.init"]
mode = "run"
result = 42
*/
struct Outer {
  struct Inner {
    int value = sizeof(Outer);
  };
  int array[10];
};
int main() {
  Outer::Inner i;
  return i.value + 2;
}
