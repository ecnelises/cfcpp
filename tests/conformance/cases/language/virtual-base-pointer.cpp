/* cf-test
purpose = "A single conversion routine handles standalone and embedded bases plus null."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  int pad[11];
};
V *up(L *p) { return p; }
int main() {
  D d;
  L l;
  return up(nullptr) == nullptr && up(&d) == static_cast<V *>(&d) &&
                 up(&l)->n == 42
             ? 42
             : 1;
}
