/* cf-test
purpose = "Direct initialization accepts a qualification conversion on the result of an explicit conversion function, including member pointers and direct reference binding."
clauses = ["over.match.conv", "over.match.ref", "conv.qual", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Source {
  int n = 42;
  explicit operator int *() { return &n; }
};
struct Deep {
  int n = 42;
  int *ptr = &n;
  explicit operator int **() { return &ptr; }
};
struct Location {
  int *ptr;
};
using Field = int *Location::*;
using View = const int *const Location::*;
struct Choose {
  explicit operator Field() { return &Location::ptr; }
};
struct Bound {
  int n = 42;
  int *ptr = &n;
  explicit operator int *&() { return ptr; }
};
int main() {
  Source x;
  const int *p(x);
  if (p != &x.n || static_cast<const int *>(x) != p) return 1;
  Deep y;
  const int *const *slot(y);
  if (*slot != &y.n) return 2;
  Location value{&x.n};
  View field(Choose{});
  if (value.*field != p) return 3;
  Bound z;
  const int *const &ref(z);
  if (&ref != &z.ptr) return 4;
  return *ref;
}
