struct Shared { static int n; };
struct Ref { int *p; };
template<int *P> int next() { return ++*P; }
template<Ref R> int *address() { return R.p; }
namespace {
struct Own { static int n; };
int Own::n;
}
int Shared::n = 20;
template int next<&Shared::n>();
template int *address<Ref{&Shared::n}>();
int peer() {
  Own::n = 16;
  return next<&Own::n>();
}
