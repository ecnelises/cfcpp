/* cf-test
purpose = "A structural class containing a pointer to a static array retains that address"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct Key {
  int *p;
  int i;
};
int x[] = {29, 42, 0};
template <Key k> int get() { return k.p[k.i]; }
int main() { return get<Key{x, 1}>(); }
