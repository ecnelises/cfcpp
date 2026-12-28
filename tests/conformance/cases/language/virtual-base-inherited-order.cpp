/* cf-test
purpose = "A new virtual base initialized before an inherited one must leave both paths to the shared object intact."
clauses = ["class.mi", "class.base.init", "conv.ptr"]
mode = "run"
result = 42
*/
int order;
struct Root {
  int value = ++order;
};
struct Marker {
  long long key = ++order;
};
struct Left : virtual Root {
  int a = ++order;
};
struct Right : virtual Root {
  int b = ++order;
};
struct Joined : virtual Marker, Left, Right {
  int c = ++order;
};
int main() {
  Joined d;
  Left &l = d;
  Right &r = d;
  if (d.key != 1 || l.value != 2 || d.a != 3 || d.b != 4 || d.c != 5)
    return 1;
  r.value = 41;
  return l.value + int(d.key);
}
