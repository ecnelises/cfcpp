/* cf-test
purpose = "A field of a local guard hides an enclosing function parameter inside its destructor"
clauses = ["basic.lookup.unqual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Item { int n; void set(int i) { n = i; } };
void use(Item* obj) {
  struct Reset {
    Item& obj;
    ~Reset() { obj.set(42); }
  } reset{*obj};
}
int main() { Item item{0}; use(&item); return item.n; }
