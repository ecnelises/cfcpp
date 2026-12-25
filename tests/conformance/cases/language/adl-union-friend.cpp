/* cf-test
purpose = "A union contributes its hidden friend to argument-dependent lookup."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
union Item {
  int value;
  friend int get(Item i) { return i.value; }
};
int main() { return get(Item{42}); }
