/* cf-test
purpose = "A member alias takes precedence over an enclosing concept."
clauses = ["temp.concept", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class T>
concept Item = true;
struct X {
  using Item = int;
  Item value = 40;
  Item get() const { return value + 2; }
};
int main() { return X{}.get(); }
