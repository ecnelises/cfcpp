/* cf-test
purpose = "A qualified friend declaration grants access to the named ordinary member function."
clauses = ["class.friend", "class.access"]
mode = "run"
result = 42
*/
struct Box;
struct Access { int get(const Box &); };
struct Box {
private:
  int value = 42;
  friend int Access::get(const Box &);
};
int Access::get(const Box &b) { return b.value; }
int main() {
  Access a;
  Box b;
  return a.get(b);
}
