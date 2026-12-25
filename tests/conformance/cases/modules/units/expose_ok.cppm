export module expose_ok;
namespace {
struct Hidden {
  int v;
};
}
static Hidden make(int x) { return Hidden{x}; }
using LocalAlias = Hidden;
export int run();
module :private;
Hidden helper() {
  LocalAlias a = make(42);
  return a;
}
int run() { return helper().v; }
