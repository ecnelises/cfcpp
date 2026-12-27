/* cf-test
purpose = "A static member address used as a pointer or structural argument has the linkage of the class, including across explicit instantiations."
clauses = ["basic.link", "temp.type", "temp.explicit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-member-address.cc"]
*/
struct Shared { static int n; };
struct Ref { int *p; };
template<int *P> int next() { return ++*P; }
template<Ref R> int *address() { return R.p; }
namespace {
struct Own { static int n; };
int Own::n;
}
extern template int next<&Shared::n>();
extern template int *address<Ref{&Shared::n}>();
int peer();
int main() {
  Own::n = 3;
  if (address<Ref{&Shared::n}>() != &Shared::n || next<&Shared::n>() != 21)
    return 1;
  if (next<&Own::n>() != 4 || peer() != 17 || Own::n != 4)
    return 2;
  return Shared::n * 2;
}
