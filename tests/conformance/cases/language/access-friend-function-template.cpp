/* cf-test
purpose = "An inline function template friend reads private data after deduction."
clauses = ["class.friend","temp.friend"]
mode = "run"
result = 42
*/
class Box {
  int value = 42;
  template <class T> friend int read(const Box &x, T) { return x.value; }
};
int main() {
  Box b;
  return read(b, 2);
}
