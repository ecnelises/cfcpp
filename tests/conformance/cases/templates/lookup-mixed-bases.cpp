/* cf-test
purpose = "Only fixed bases participate before reaching a class template parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct X {int value;};
struct A { using T = X; };
template<class U> struct B { using T = int; };
template<class T> struct D : A, B<T> {
  int run() { T item{42}; return item.value; }
};
int main() { D<char> d; return d.run(); }
