/* cf-test
purpose = "The implicit qualified call to a protected base destructor is valid in a derived destructor definition."
clauses = ["class.dtor", "class.protected"]
mode = "run"
result = 42
*/
int total;
struct Base {
protected:
  ~Base() { total += 40; }
};
struct Owner : Base {
  ~Owner() { total += 2; }
};
int main() {
  { Owner x; }
  return total;
}
