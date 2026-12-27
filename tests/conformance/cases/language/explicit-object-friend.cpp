/* cf-test
purpose = "A qualified friend redeclaration can grant a member function with an explicit object parameter access to a private field."
clauses = ["dcl.fct", "class.friend", "expr.unary.op"]
mode = "run"
result = 42
years = [23, 26]
*/
struct Box;
struct Reader {
  int get(this const Reader &, const Box &);
};
struct Box {
private:
  int value = 42;
  friend int Reader::get(this const Reader &, const Box &);
};
int Reader::get(this const Reader &, const Box &box) {
  return box.value;
}
int main() {
  Reader r;
  Box box;
  auto p = &Reader::get;
  return p(r, box);
}
