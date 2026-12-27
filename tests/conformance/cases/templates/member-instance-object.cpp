/* cf-test
purpose = "An explicit instantiation of an explicit object member template includes the object parameter."
clauses = ["temp.explicit", "dcl.fct", "temp.deduct.decl"]
mode = "run"
result = 42
years = [23, 26]
*/
struct Counter {
  int n;
  template<class Self> int add(this Self &self, int v) {
    return self.n + v;
  }
};
template int Counter::add<Counter>(this Counter &, int);
int main() {
  Counter c{40};
  int (*p)(Counter &, int) = &Counter::add<Counter>;
  return p(c, 2);
}
